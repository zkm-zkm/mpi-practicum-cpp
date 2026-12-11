// MPIBegin63 (3-модуль, 19-нұсқа)
// Әр бағынышты процесте үш сан берілген: бір нақты және екі бүтін. Үш саннан тұратын
// туынды типті (екі бүтін және бір нақты) пайдаланып, сандарды бағынышты процестерден
// бас процеске жіберу және оларды жіберуші рангтерінің өсу ретімен шығару.
#include "pt.h"
#include <cstddef>
using namespace pt;

struct Data { int n1, n2; double a; };   // туынды типке сәйкес құрылым

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin63",
          "Әр бағынышты процесте бір нақты және екі бүтін сан. (int, int, double) туынды\n"
          "типі арқылы сандарды бас процеске жіберу, рангтер ретімен шығару.", 2);

    Input([](int r, Asker& in) {
        if (r > 0) { in.d("нақты сан"); in.i("1-бүтін сан"); in.i("2-бүтін сан"); }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // MPI_Type_create_struct: 2 бүтін + 1 нақты, өріс ығысулары offsetof арқылы
    int          blocklens[2] = {2, 1};
    MPI_Aint     offsets[2]   = {offsetof(Data, n1), offsetof(Data, a)};
    MPI_Datatype types[2]     = {MPI_INT, MPI_DOUBLE};
    MPI_Datatype dtype;
    MPI_Type_create_struct(2, blocklens, offsets, types, &dtype);
    MPI_Type_commit(&dtype);

    if (rank > 0) {
        Data d;
        d.a = GetD(); d.n1 = GetI(); d.n2 = GetI();
        MPI_Send(&d, 1, dtype, 0, 0, MPI_COMM_WORLD);
    } else {
        for (int r = 1; r < size; r++) {
            Data d; MPI_Status s;
            MPI_Recv(&d, 1, dtype, r, 0, MPI_COMM_WORLD, &s);
            Put(d.a, d.n1, d.n2);            // берілген ретпен: нақты, бүтін, бүтін
        }
    }
    MPI_Type_free(&dtype);
    // ----------------------------------------

    Finish();
    return 0;
}
