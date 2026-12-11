// MPIBegin49 (3-модуль, 19-нұсқа)
// Әр процесте K + 5 саннан тұратын жиын берілген (K – процестер саны).
// MPI_Reduce функциясын MPI_MIN операциясымен пайдаланып, реттік нөмірі бірдей
// элементтердің ең кішісін табу және алынған минимумдарды бас процесте шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin49",
          "Әр процесте K + 5 нақты сан. MPI_Reduce (MPI_MIN) арқылы реттік нөмірі бірдей\n"
          "элементтердің минимумдарын тауып, бас процесте шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        for (int i = 1; i <= K + 5; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = size + 5;
    std::vector<double> a(n), res(n);
    for (int i = 0; i < n; i++) a[i] = GetD();
    MPI_Reduce(a.data(), res.data(), n, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);
    if (rank == 0)
        for (int i = 0; i < n; i++) Put(res[i]);
    // ----------------------------------------

    Finish();
    return 0;
}
