// MPIBegin35 (4-модуль, 19-нұсқа)
// Бас процесте K саннан тұратын жиын берілген (K – процестер саны). MPI_Scatter
// функциясын пайдаланып, әр процеске (бас процесті қоса) бір саннан жіберу және әр
// процесте алынған санды шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin35",
          "Бас процесте K нақты сан. MPI_Scatter арқылы әр процеске бір саннан тарату\n"
          "және алынған санды шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        if (r == 0) for (int i = 1; i <= K; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    std::vector<double> all(size);
    if (rank == 0) for (int i = 0; i < size; i++) all[i] = GetD();
    double a;
    MPI_Scatter(all.data(), 1, MPI_DOUBLE, &a, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    Put(a);
    // ----------------------------------------

    Finish();
    return 0;
}
