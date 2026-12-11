// MPIBegin98 (5-модуль, 19-нұсқа)
// Процестер саны тақ: K = 2N + 1 (1 < N < 5); әр процесте бүтін A саны берілген.
// MPI_Graph_create функциясымен граф топологиясын анықтау: бас процесс барлық тақ рангті
// процестермен (1, 3, …, 2N − 1) байланысқан, ал әр жұп оң R рангті процесс (2, 4, …, 2N)
// R − 1 процесімен байланысқан (N сәулелі жұлдыз). A санын әр процестен оның барлық
// көршілеріне жіберу. Көршілер санын және рангтерін MPI_Graph_neighbors_count және
// MPI_Graph_neighbors арқылы анықтап, жіберуді MPI_Send және MPI_Recv арқылы орындау.
// Барлық процестерде алынған сандарды жіберуші рангтерінің өсу ретімен шығару.
#include "pt.h"
#include <algorithm>
#include <iostream>
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin98",
          "K = 2N + 1 (K = 5, 7, 9), әр процесте бүтін A. MPI_Graph_create арқылы N сәулелі\n"
          "жұлдыз; әр процесс A-ны көршілеріне MPI_Send/MPI_Recv арқылы жібереді.", 5);
    if (size % 2 == 0 || size > 9) {
        if (rank == 0) std::cout << "Процестер саны 5, 7 немесе 9 болуы керек.\n";
        MPI_Finalize(); return 0;
    }

    Input([](int r, Asker& in) { in.i("A (бүтін сан)"); });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = (size - 1) / 2;

    // index[i] – 0..i төбелерінің дәрежелерінің жиынтық қосындысы, edges – көршілер тізімі
    std::vector<int> index, edges;
    for (int i = 1; i < size; i += 2) edges.push_back(i);          // 0 → 1, 3, ..., 2N−1
    index.push_back(n);
    for (int r = 1; r < size; r++) {
        if (r % 2 == 1) { edges.push_back(0); edges.push_back(r + 1); }   // тақ R → 0, R+1
        else            { edges.push_back(r - 1); }                       // жұп R → R−1
        index.push_back((int)edges.size());
    }
    MPI_Comm graph;
    MPI_Graph_create(MPI_COMM_WORLD, size, index.data(), edges.data(), 0, &graph);

    int cnt;
    MPI_Graph_neighbors_count(graph, rank, &cnt);
    std::vector<int> nb(cnt);
    MPI_Graph_neighbors(graph, rank, cnt, nb.data());
    std::sort(nb.begin(), nb.end());

    int A = GetI();
    // бір бүтін саннан тұратын хабарламалар буферленеді, сондықтан алдымен барлық Send,
    // содан кейін барлық Recv орындау тұйықталуға әкелмейді
    for (int j = 0; j < cnt; j++) MPI_Send(&A, 1, MPI_INT, nb[j], 0, graph);
    for (int j = 0; j < cnt; j++) {
        int b; MPI_Status s;
        MPI_Recv(&b, 1, MPI_INT, nb[j], 0, graph, &s);   // көршілердің рангтерінің өсу ретімен
        Put(b);
    }
    MPI_Comm_free(&graph);
    // ----------------------------------------

    Finish();
    return 0;
}
