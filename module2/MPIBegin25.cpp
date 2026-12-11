// MPIBegin25 (2-модуль, 19-нұсқа)
// Әр процесте нақты сан берілген. MPI_Sendrecv_replace функциясы арқылы бастапқы
// сандардың ретін керісінше өзгерту (0-процестің саны соңғы процеске, 1-процестің
// саны соңғысының алдындағы процеске, ..., соңғы процестің саны 0-процеске).
// Әр процесте алынған санды шығару.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin25",
          "Әр процесте нақты сан. MPI_Sendrecv_replace арқылы сандардың ретін керісінше\n"
          "өзгерту (0 <-> K-1, 1 <-> K-2, ...). Алынған санды шығару.");

    Input([](int r, Asker& in) { in.d("нақты сан"); });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    double a = GetD();
    int partner = size - 1 - rank;   // жұп процесс (K тақ болса, ортаңғысы — өзі)
    MPI_Status s;
    MPI_Sendrecv_replace(&a, 1, MPI_DOUBLE, partner, 0, partner, 0, MPI_COMM_WORLD, &s);
    Put(a);
    // ----------------------------------------

    Finish();
    return 0;
}
