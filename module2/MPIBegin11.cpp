// MPIBegin11 (2-модуль, 19-нұсқа)
// Бас процесте нақты сандар жиыны берілген; сандар саны бағынышты процестер
// санына тең. MPI_Send арқылы әр бағынышты процеске бір саннан жіберу (бірінші
// сан — 1-процеске, екінші — 2-процеске, т.с.с.) және алынған сандарды шығару.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin11",
          "Бас процесте K-1 нақты сан берілген. MPI_Send арқылы бірінші санды 1-процеске,\n"
          "екіншісін 2-процеске, т.с.с. жіберіп, бағынышты процестерде шығару.", 2);

    Input([](int r, Asker& in) {
        if (r == 0)
            for (int k = 1; k < pt::size; k++) in.d("сан №" + std::to_string(k) + " (" + std::to_string(k) + "-процесс үшін)");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        for (int i = 1; i < size; i++) {
            double a = GetD();
            MPI_Send(&a, 1, MPI_DOUBLE, i, 0, MPI_COMM_WORLD);
        }
    } else {
        double b;
        MPI_Status s;
        MPI_Recv(&b, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, &s);
        Put(b);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
