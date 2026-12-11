// MPIBegin65 (3-модуль, 19-нұсқа)
// R рангті әр бағынышты процесте R үштік сан берілген (R – процестің рангі). Әр
// үштіктің алғашқы екі саны – бүтін, соңғысы – нақты. Үш саннан тұратын туынды типті
// (екі бүтін және бір нақты) пайдаланып, сандарды бас процеске жіберу және оларды
// жіберуші рангтерінің өсу ретімен шығару.
#include "pt.h"
#include <cstddef>
#include <vector>
using namespace pt;

struct Data { int n1, n2; double a; };

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin65",
          "R рангті бағынышты процесте R үштік (бүтін, бүтін, нақты). Туынды тип және\n"
          "MPI_Gatherv арқылы барлық үштіктерді бас процеске жинап, рангтер ретімен шығару.", 2);

    Input([](int r, Asker& in) {
        for (int t = 1; t <= r; t++) {
            std::string p = std::to_string(t) + "-үштік, ";
            in.i(p + "1-бүтін"); in.i(p + "2-бүтін"); in.d(p + "нақты");
        }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int          blocklens[2] = {2, 1};
    MPI_Aint     offsets[2]   = {offsetof(Data, n1), offsetof(Data, a)};
    MPI_Datatype types[2]     = {MPI_INT, MPI_DOUBLE};
    MPI_Datatype tmp, dtype;
    MPI_Type_create_struct(2, blocklens, offsets, types, &tmp);
    // массив элементтерінің арасындағы қадам sizeof(Data) болуы үшін өлшемін нақтылаймыз
    MPI_Type_create_resized(tmp, 0, sizeof(Data), &dtype);
    MPI_Type_commit(&dtype);
    MPI_Type_free(&tmp);

    std::vector<Data> my(rank);
    for (int t = 0; t < rank; t++) { my[t].n1 = GetI(); my[t].n2 = GetI(); my[t].a = GetD(); }

    // r процесінен r элемент қабылданады; ығысулар: 0, 0, 1, 3, 6, ...
    std::vector<int> counts(size), displs(size);
    int total = 0;
    for (int r = 0; r < size; r++) { counts[r] = r; displs[r] = total; total += r; }
    std::vector<Data> all(total > 0 ? total : 1);
    MPI_Gatherv(my.data(), rank, dtype, all.data(), counts.data(), displs.data(), dtype,
                0, MPI_COMM_WORLD);
    if (rank == 0)
        for (int i = 0; i < total; i++) Put(all[i].n1, all[i].n2, all[i].a);

    MPI_Type_free(&dtype);
    // ----------------------------------------

    Finish();
    return 0;
}
