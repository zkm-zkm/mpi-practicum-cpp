// MPIBegin32 (4-модуль, 19-нұсқа)
// Әр процесте нақты сан берілген. MPI_Gather функциясын пайдаланып, сандарды бас
// процеске жіберу және оларды жіберуші рангтерінің өсу ретімен шығару (бірінші болып
// бас процестің өз саны шығарылады).
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin32",
          "Әр процесте нақты сан. MPI_Gather арқылы сандарды бас процеске жинап,\n"
          "рангтердің өсу ретімен шығару.");

    Input([](int r, Asker& in) { in.d("нақты сан"); });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    double a = GetD();
    std::vector<double> all(size);
    MPI_Gather(&a, 1, MPI_DOUBLE, all.data(), 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    if (rank == 0)
        for (double x : all) Put(x);
    // ----------------------------------------

    Finish();
    return 0;
}
