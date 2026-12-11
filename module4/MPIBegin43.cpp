// MPIBegin43 (4-модуль, 19-нұсқа)
// Әр процесте K саннан тұратын жиын берілген. MPI_Alltoall функциясын пайдаланып,
// әр процеске барлық жиындардан бір саннан жіберу: 0-процеске жиындардың бірінші
// сандары, 1-процеске екінші сандары, т.с.с. Әр процесте сандарды жіберуші рангтерінің
// өсу ретімен шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin43",
          "Әр процесте K нақты сан. MPI_Alltoall арқылы R процесіне барлық жиындардың\n"
          "R-ші сандарын жинап, рангтер ретімен шығару (матрицаны транспонирлеу).");

    int K = size;
    Input([K](int r, Asker& in) {
        for (int i = 1; i <= K; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    std::vector<double> a(size), b(size);
    for (int i = 0; i < size; i++) a[i] = GetD();
    MPI_Alltoall(a.data(), 1, MPI_DOUBLE, b.data(), 1, MPI_DOUBLE, MPI_COMM_WORLD);
    for (double x : b) Put(x);
    // ----------------------------------------

    Finish();
    return 0;
}
