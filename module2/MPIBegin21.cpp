// MPIBegin21 (2-модуль, 19-нұсқа)
// Әр процесте екі сан берілген: нақты A және бүтін N; барлық N сандары 0-ден K-1-ге
// дейінгі барлық мәндерді қамтиды (K — процестер саны). MPI_Send және MPI_Recv
// (MPI_ANY_SOURCE параметрімен) арқылы әр процестен A санын N процеске жіберу және
// алынған санды, сондай-ақ ол алынған процестің рангін шығару.
#include "pt.h"
#include <set>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin21",
          "Әр процесте нақты A және бүтін N (барлық N — 0..K-1 сандарының алмастыруы).\n"
          "A санын N процеске жіберу; алынған санды және жіберуші рангін шығару.");

    std::set<int> used;  // N мәндері қайталанбауы керек
    Input([&](int r, Asker& in) {
        in.d("A (нақты сан)");
        int n = in.i("N (қабылдаушы процесс, 0.." + std::to_string(pt::size - 1) + ")", 0, pt::size - 1,
                     [&](int x) { return used.count(x) == 0; }, "Бұл N басқа процесте бұрын берілген.");
        used.insert(n);
    });

    // ---------- Тапсырманың шешімі ----------
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    double a = GetD();
    int n = GetI();
    if (n == rank) {
        // Санды өзіне жіберу керек. MS-MPI алдын ала Recv шақырылмаса өзіне MPI_Send
        // жасауға тыйым салады (deadlock), сондықтан сан процестің өзінде қалады.
        // Басқа процестер бұл процеске жібермейді (N — алмастыру), яғни Recv керек емес.
        Put(a, rank);
    } else {
        MPI_Send(&a, 1, MPI_DOUBLE, n, 0, MPI_COMM_WORLD);
        double b;
        MPI_Status s;
        MPI_Recv(&b, 1, MPI_DOUBLE, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &s);
        Put(b, s.MPI_SOURCE);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
