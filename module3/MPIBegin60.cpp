// MPIBegin60 (3-модуль, 19-нұсқа)
// Әр бағынышты процесте үш бүтін сан берілген. Үш бүтін саннан тұратын производный
// (туынды) типті және бір коллективтік жіберу операциясын пайдаланып, сандарды бағынышты
// процестерден бас процеске жіберу және оларды жіберуші рангтерінің өсу ретімен шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin60",
          "Әр бағынышты процесте үш бүтін сан. 3 бүтін саннан тұратын туынды тип және\n"
          "MPI_Gatherv арқылы сандарды бас процеске жинап, рангтер ретімен шығару.", 2);

    Input([](int r, Asker& in) {
        if (r > 0) { in.i("1-бүтін сан"); in.i("2-бүтін сан"); in.i("3-бүтін сан"); }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    MPI_Datatype triple;                       // туынды тип: қатар тұрған 3 бүтін сан
    MPI_Type_contiguous(3, MPI_INT, &triple);
    MPI_Type_commit(&triple);

    int my[3] = {0, 0, 0};
    if (rank > 0) for (int i = 0; i < 3; i++) my[i] = GetI();

    // бас процесс өзі ештеңе жібермейді (sendcount = 0), қалғандары – бір triple-ден
    std::vector<int> counts(size, 1), displs(size), all(3 * size);
    counts[0] = 0;
    for (int r = 0; r < size; r++) displs[r] = r - 1 < 0 ? 0 : r - 1;
    MPI_Gatherv(my, rank == 0 ? 0 : 1, triple,
                all.data(), counts.data(), displs.data(), triple, 0, MPI_COMM_WORLD);
    if (rank == 0)
        for (int i = 0; i < 3 * (size - 1); i++) Put(all[i]);

    MPI_Type_free(&triple);
    // ----------------------------------------

    Finish();
    return 0;
}
