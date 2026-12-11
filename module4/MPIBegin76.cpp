// MPIBegin76 (4-модуль, 19-нұсқа)
// Бас процесте бүтін K саны және K нақты саннан тұратын жиын, әр бағынышты процесте
// 0 немесе 1 мәнін қабылдайтын бүтін N саны берілген (N = 1 болатын бағынышты процестер
// саны K-ға тең). MPI_Comm_split функциясын және бір коллективтік жіберу операциясын
// пайдаланып, бас процестен N = 1 болатын әр бағынышты процеске бір нақты саннан жіберу
// және осы процестерде алынған сандарды шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin76",
          "Бас процесте K және K нақты сан, бағынышты процестерде N (0/1), N = 1 процестер\n"
          "саны = K. MPI_Comm_split + MPI_Scatterv арқылы N = 1 процестерге бір саннан тарату.", 2);

    int procs = size;
    int K = 0, ones = 0;   // енгізуді тексеру үшін (тек 0-процесте қолданылады)
    Input([procs, &K, &ones](int r, Asker& in) {
        if (r == 0) {
            K = in.i("K (N = 1 болатын процестер саны)", 1, procs - 1);
            for (int i = 1; i <= K; i++) in.d(std::to_string(i) + "-нақты сан");
        } else {
            int left = procs - 1 - r;   // осы процестен кейін қалған бағынышты процестер
            int n = in.i("N (0 немесе 1)", 0, 1, [&](int v) {
                return ones + v <= K && ones + v + left >= K;
            }, "N = 1 болатын процестер саны дәл K = " + std::to_string(K) + " болуы керек.");
            ones += n;
        }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int N = 0, k = 0;
    std::vector<double> data;
    if (rank == 0) {
        k = GetI();
        data.resize(k);
        for (int i = 0; i < k; i++) data[i] = GetD();
    } else N = GetI();

    // бас процесс және N = 1 процестер бір коммуникаторға (color = 0) кіреді
    MPI_Comm comm;
    MPI_Comm_split(MPI_COMM_WORLD, (rank == 0 || N == 1) ? 0 : MPI_UNDEFINED, rank, &comm);
    if (comm != MPI_COMM_NULL) {
        int csize;
        MPI_Comm_size(comm, &csize);                  // csize = K + 1
        std::vector<int> counts(csize, 1), displs(csize);
        counts[0] = 0;                                // бас процесс өзіне ештеңе жібермейді
        for (int i = 1; i < csize; i++) displs[i] = i - 1;
        double x = 0;
        MPI_Scatterv(data.data(), counts.data(), displs.data(), MPI_DOUBLE,
                     &x, rank == 0 ? 0 : 1, MPI_DOUBLE, 0, comm);
        if (rank != 0) Put(x);
        MPI_Comm_free(&comm);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
