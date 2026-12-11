// MPIBegin79 (4-модуль, 19-нұсқа)
// Әр процесте 0 немесе 1 мәнін қабылдайтын бүтін N саны берілген (N = 1 болатын кемінде
// бір процесс бар). Сонымен қатар N = 1 болатын әр процесте нақты A саны берілген.
// MPI_Comm_split функциясын және бір коллективтік жіберу операциясын пайдаланып, A
// сандарын N = 1 болатын барлық процестерге жіберу және оларды жіберуші рангтерінің
// өсу ретімен шығару (осы процестің өз санын қоса).
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin79",
          "Әр процесте N (0/1), N = 1 процестерде нақты A. MPI_Comm_split + MPI_Allgather\n"
          "арқылы A сандарын N = 1 процестердің барлығына жинап, рангтер ретімен шығару.");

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
        int csize;
        MPI_Comm_size(comm, &csize);
        std::vector<double> all(csize);
        MPI_Allgather(&A, 1, MPI_DOUBLE, all.data(), 1, MPI_DOUBLE, comm);
        for (double x : all) Put(x);
        MPI_Comm_free(&comm);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
