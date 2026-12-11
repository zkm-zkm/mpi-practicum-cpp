// MPIBegin7 (2-модуль, 19-нұсқа)
// Әр бағынышты процесте бүтін сан берілген. Бұл сандарды MPI_Send және MPI_Recv
// (стандартты блоктаушы функциялар) арқылы бас процеске жіберіп, бас процесте
// шығару. Сандар жіберген процестердің рангтерінің өсу ретімен шығарылады.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin7",
          "Әр бағынышты процесте бүтін сан берілген. Оларды MPI_Send/MPI_Recv арқылы\n"
          "бас процеске жіберіп, рангтердің өсу ретімен бас процесте шығару.", 2);

    Input([](int r, Asker& in) { if (r > 0) in.i("бүтін сан"); });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        MPI_Status s;
        for (int i = 1; i < size; i++) {          // рангтердің өсу ретімен қабылдау
            int b;
            MPI_Recv(&b, 1, MPI_INT, i, 0, MPI_COMM_WORLD, &s);
            Put(b);
        }
    } else {
        int a = GetI();
        MPI_Send(&a, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
