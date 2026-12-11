// MPIBegin47 (4-модуль, 19-нұсқа)
// Әр процесте K + 1 саннан тұратын жиын берілген. MPI_Alltoallv функциясын пайдаланып,
// әр процеске әр жиыннан екі саннан жіберу: 0-процеске соңғы екі сан, 1-процеске
// соңғысының алдындағы екі сан, …, соңғы процеске әр жиынның алғашқы екі саны.
// Әр процесте алынған сандарды шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin47",
          "Әр процесте K + 1 нақты сан. MPI_Alltoallv арқылы j процесіне әр жиыннан\n"
          "(K−1−j)-ші және (K−j)-ші элементтерді (0-ден санағанда) жіберу және шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        for (int i = 1; i <= K + 1; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    std::vector<double> a(size + 1), b(2 * size);
    for (int i = 0; i <= size; i++) a[i] = GetD();
    std::vector<int> scounts(size, 2), sdispls(size), rcounts(size, 2), rdispls(size);
    for (int j = 0; j < size; j++) {
        sdispls[j] = size - 1 - j;   // j процесіне a[K−1−j], a[K−j] (қабаттасатын жұптар)
        rdispls[j] = 2 * j;          // j процесінен алынған екі сан – b[2j], b[2j+1]
    }
    MPI_Alltoallv(a.data(), scounts.data(), sdispls.data(), MPI_DOUBLE,
                  b.data(), rcounts.data(), rdispls.data(), MPI_DOUBLE, MPI_COMM_WORLD);
    for (double x : b) Put(x);
    // ----------------------------------------

    Finish();
    return 0;
}
