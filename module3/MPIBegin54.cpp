// MPIBegin54 (3-модуль, 19-нұсқа)
// Әр процесте 2K саннан тұратын жиын берілген. MPI_Reduce_scatter функциясын
// пайдаланып, реттік нөмірі бірдей элементтердің максимумдарын табу және әр процеске
// екі максимумнан жіберу (алғашқы екеуі – 0-процеске, келесі екеуі – 1-процеске, т.с.с.).
// Әр процесте алынған деректерді шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin54",
          "Әр процесте 2K нақты сан. MPI_Reduce_scatter (MPI_MAX) арқылы максимумдарды тауып,\n"
          "әр процеске екі максимумнан тарату және шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        for (int i = 1; i <= 2 * K; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = 2 * size;
    std::vector<double> a(n);
    for (int i = 0; i < n; i++) a[i] = GetD();
    std::vector<int> counts(size, 2);   // әр процеске нәтиженің 2 элементі
    double res[2];
    MPI_Reduce_scatter(a.data(), res, counts.data(), MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
    Put(res[0], res[1]);
    // ----------------------------------------

    Finish();
    return 0;
}
