// MPIBegin20 (2-модуль, 19-нұсқа)
// Әр процесте екі бүтін сан берілген. MPI_Send және MPI_Recv арқылы бірінші санды
// алдыңғы процеске, екіншісін келесі процеске жіберу (0-процесс үшін алдыңғысы —
// соңғы процесс, соңғы процесс үшін келесісі — 0-процесс). Әр процесте алдыңғы және
// келесі процестерден алынған сандарды (осы ретпен) шығару.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin20",
          "Әр процесте екі бүтін сан. Біріншісін алдыңғы процеске, екіншісін келесі процеске\n"
          "жіберу (сақиналы). Алдыңғы және келесі процестерден алынған сандарды шығару.", 2);

    Input([](int r, Asker& in) { in.i("1-сан (алдыңғыға)"); in.i("2-сан (келесіге)"); });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int prev = (rank - 1 + size) % size;
    int next = (rank + 1) % size;
    int a1 = GetI(), a2 = GetI();
    // тег 1 — «алдыңғыға» жіберілген сан, тег 2 — «келесіге» жіберілген сан
    // (тегтер K = 2 жағдайында, яғни prev == next болғанда, хабарламаларды ажыратады)
    MPI_Send(&a1, 1, MPI_INT, prev, 1, MPI_COMM_WORLD);
    MPI_Send(&a2, 1, MPI_INT, next, 2, MPI_COMM_WORLD);
    int fromPrev, fromNext;
    MPI_Status s;
    MPI_Recv(&fromPrev, 1, MPI_INT, prev, 2, MPI_COMM_WORLD, &s);  // алдыңғы өзінің 2-санын жібереді
    MPI_Recv(&fromNext, 1, MPI_INT, next, 1, MPI_COMM_WORLD, &s);  // келесі өзінің 1-санын жібереді
    Put(fromPrev, fromNext);
    // ----------------------------------------

    Finish();
    return 0;
}
