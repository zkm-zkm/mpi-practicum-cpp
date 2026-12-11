// MPIBegin81 (4-модуль, 19-нұсқа)
// Әр процесте 0 немесе 1 мәнін қабылдайтын бүтін N саны берілген (N = 1 болатын кемінде
// бір процесс бар). Сонымен қатар N = 1 болатын әр процесте нақты A саны берілген.
// MPI_Comm_split функциясын және бір коллективтік редукция операциясын пайдаланып,
// барлық A сандарының қосындысын табу және оны N = 1 болатын барлық процестерде шығару.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin81",
          "Әр процесте N (0/1), N = 1 процестерде нақты A. MPI_Comm_split + MPI_Allreduce\n"
          "(MPI_SUM) арқылы A сандарының қосындысын N = 1 процестердің барлығында шығару.");

    int procs = size, ones = 0;
    Input([procs, &ones](int r, Asker& in) {
        bool last = (r == procs - 1);
        int n = in.i("N (0 немесе 1)", 0, 1, [&](int v) { return !(last && ones + v == 0); },
                     "N = 1 болатын кемінде бір процесс болуы керек.");
        ones += n;
        if (n == 1) in.d("A (нақты сан)");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int N = GetI();
    double A = (N == 1) ? GetD() : 0;

    MPI_Comm comm;
    MPI_Comm_split(MPI_COMM_WORLD, N == 1 ? 0 : MPI_UNDEFINED, rank, &comm);
    if (comm != MPI_COMM_NULL) {
        double sum;
        MPI_Allreduce(&A, &sum, 1, MPI_DOUBLE, MPI_SUM, comm);
        Put(sum);
        MPI_Comm_free(&comm);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
