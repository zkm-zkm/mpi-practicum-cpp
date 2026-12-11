// pt.h — пернетақтадан енгізу және нәтижені шығаруға арналған көмекші модуль.
//
// mpiexec кезінде пернетақта (stdin) тек 0-процесске қосылады. Сондықтан:
//   1) 0-процесс әр процеске тиесілі бастапқы деректерді пайдаланушыдан
//      сұрап алады және оларды жеке коммуникатор (io) арқылы сол процеске жібереді;
//   2) әр процесс өз деректерін GetI()/GetD() функцияларымен оқиды;
//   3) әр процесс нәтижесін Put(...) арқылы шығарады, ал соңында Finish()
//      барлық нәтижелерді 0-процеске жинап, ранг бойынша ретімен экранға басады.
// Көмекші хабарламалар MPI_COMM_WORLD-тың көшірмесі (io) арқылы жүреді, сондықтан
// тапсырманың өз хабарламаларына (MPI_ANY_SOURCE, MPI_ANY_TAG) әсер етпейді.
#pragma once
#include <mpi.h>
#include <cstdlib>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace pt {

inline MPI_Comm io = MPI_COMM_NULL;
inline int rank = 0, size = 1;
inline std::vector<double> inbuf;
inline size_t inpos = 0;
inline std::ostringstream outbuf;

// Бір сөзді (token) оқып, оны толығымен санға түрлендіру. Үтір нүктеге ауыстырылады.
template <class T> bool readNum(T& x) {
    std::string tok;
    if (!(std::cin >> tok)) { std::cout << "\nЕнгізу аяқталды.\n" << std::flush; MPI_Abort(MPI_COMM_WORLD, 1); }
    if (std::getenv("PT_ECHO")) std::cout << tok << "\n";  // есепке арналған: енгізілген мәнді қайталау
    for (char& c : tok) if (c == ',') c = '.';
    std::istringstream ss(tok);
    T v;
    if (!(ss >> v) || ss.peek() != EOF) return false;
    x = v;
    return true;
}

// 0-процесте бір процестің деректерін сұрайтын объект
struct Asker {
    int r;                    // деректер кімге арналған (процесс рангі)
    std::vector<double> data; // енгізілген мәндер

    // Бүтін санды енгізу: [lo, hi] аралығы және қосымша тексеру ok()
    int i(const std::string& what, long long lo = std::numeric_limits<int>::min(),
          long long hi = std::numeric_limits<int>::max(),
          std::function<bool(int)> ok = nullptr, const std::string& err = "") {
        for (;;) {
            std::cout << "  Процесс " << r << " | " << what << ": " << std::flush;
            long long x;
            if (!readNum(x)) { std::cout << "    ! Бүтін сан енгізіңіз.\n"; continue; }
            if (x < lo || x > hi) { std::cout << "    ! Сан " << lo << " .. " << hi << " аралығында болуы керек.\n"; continue; }
            if (ok && !ok((int)x)) { std::cout << "    ! " << err << "\n"; continue; }
            data.push_back((double)x);
            return (int)x;
        }
    }
    // Нақты (вещественное) санды енгізу
    double d(const std::string& what) {
        for (;;) {
            std::cout << "  Процесс " << r << " | " << what << ": " << std::flush;
            double x;
            if (!readNum(x)) { std::cout << "    ! Сан енгізіңіз (мысалы 3.5 немесе 3,5).\n"; continue; }
            data.push_back(x);
            return x;
        }
    }
};

// MPI-ді іске қосу және тапсырма тақырыбын шығару
inline void Start(int* argc, char*** argv, const std::string& name, const std::string& text, int minProcs = 1) {
    MPI_Init(argc, argv);
    MPI_Comm_dup(MPI_COMM_WORLD, &io);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        std::cout << "==============================================================\n"
                  << " " << name << "   (процестер саны K = " << size << ")\n"
                  << "==============================================================\n"
                  << text << "\n--------------------------------------------------------------\n";
        if (size < minProcs)
            std::cout << "Бұл тапсырма үшін кемінде " << minProcs << " процесс керек: mpiexec -n "
                      << minProcs << " ...\n";
    }
    if (size < minProcs) { MPI_Finalize(); std::exit(0); }
}

// Деректерді енгізу: ask(r, in) 0-процесте r = 0..K-1 үшін кезекпен шақырылады
inline void Input(const std::function<void(int, Asker&)>& ask) {
    if (rank == 0) {
        std::cout << "ДЕРЕКТЕРДІ ЕНГІЗУ:\n";
        for (int r = 0; r < size; r++) {
            Asker a{r, {}};
            ask(r, a);
            int n = (int)a.data.size();
            if (r == 0) inbuf = a.data;
            else {
                MPI_Send(&n, 1, MPI_INT, r, 0, io);
                if (n > 0) MPI_Send(a.data.data(), n, MPI_DOUBLE, r, 1, io);
            }
        }
    } else {
        int n; MPI_Status s;
        MPI_Recv(&n, 1, MPI_INT, 0, 0, io, &s);
        inbuf.resize(n);
        if (n > 0) MPI_Recv(inbuf.data(), n, MPI_DOUBLE, 0, 1, io, &s);
    }
    inpos = 0;
    MPI_Barrier(io);
}

// Процестің өз бастапқы деректерін оқу (задачниктегі GetN / GetD сияқты)
inline int GetI() { return (int)inbuf.at(inpos++); }
inline double GetD() { return inbuf.at(inpos++); }

// Нәтижені шығару (задачниктегі Put сияқты): бүтін — сол күйі, нақты — 2 таңбамен
inline void PutOne(int x) { outbuf << x << "  "; }
inline void PutOne(long long x) { outbuf << x << "  "; }
inline void PutOne(double x) { outbuf << std::fixed << std::setprecision(2) << x << "  "; }
inline void PutOne(const char* s) { outbuf << s << " "; }
inline void PutOne(const std::string& s) { outbuf << s << " "; }
template <class... T> void Put(const T&... x) { (PutOne(x), ...); }

// Барлық процестердің нәтижелерін 0-процесте ранг бойынша шығару және MPI-ді аяқтау
inline void Finish() {
    MPI_Barrier(io);
    std::string s = outbuf.str();
    int len = (int)s.size();
    if (rank == 0) {
        std::cout << "--------------------------------------------------------------\nНӘТИЖЕ:\n";
        for (int r = 0; r < size; r++) {
            std::string t;
            if (r == 0) t = s;
            else {
                int n; MPI_Status st;
                MPI_Recv(&n, 1, MPI_INT, r, 2, io, &st);
                t.resize(n);
                if (n > 0) MPI_Recv(&t[0], n, MPI_CHAR, r, 3, io, &st);
            }
            std::cout << "  Процесс " << r << ": " << (t.empty() ? "(ештеңе шығарылмайды)" : t) << "\n";
        }
        std::cout << "==============================================================\n" << std::flush;
    } else {
        MPI_Send(&len, 1, MPI_INT, 0, 2, io);
        if (len > 0) MPI_Send(s.data(), len, MPI_CHAR, 0, 3, io);
    }
    MPI_Comm_free(&io);
    MPI_Finalize();
}

}  // namespace pt
