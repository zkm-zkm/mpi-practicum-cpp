// MPIBegin71 (4-модуль, 19-нұсқа)
// Бас процесте K бүтін саннан тұратын жиын берілген (K – жұп рангті процестер саны:
// 0, 2, …). MPI_Comm_group, MPI_Group_incl және MPI_Comm_create функцияларымен жұп
// рангті процестерден тұратын жаңа коммуникатор құру. Осы коммуникатор үшін бір
// коллективтік операцияны пайдаланып, әр жұп рангті процеске (бас процесті қоса) бір
// бастапқы саннан жіберу және алынған сандарды шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin71",
          "Бас процесте K бүтін сан (K – жұп рангті процестер саны). MPI_Comm_group,\n"
          "MPI_Group_incl, MPI_Comm_create арқылы жұп рангті процестер коммуникаторын құрып,\n"
          "MPI_Scatter арқылы әрқайсысына бір саннан тарату.");

    int K = (size + 1) / 2;
    Input([K](int r, Asker& in) {
        if (r == 0) for (int i = 1; i <= K; i++) in.i(std::to_string(i) + "-бүтін сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int k = (size + 1) / 2;                       // жұп рангтер саны
    std::vector<int> ranks(k);
    for (int i = 0; i < k; i++) ranks[i] = 2 * i;

    MPI_Group world_group, even_group;
    MPI_Comm even_comm;
    MPI_Comm_group(MPI_COMM_WORLD, &world_group);
    MPI_Group_incl(world_group, k, ranks.data(), &even_group);
    MPI_Comm_create(MPI_COMM_WORLD, even_group, &even_comm);  // тақ процестерде MPI_COMM_NULL

    if (even_comm != MPI_COMM_NULL) {
        std::vector<int> all(k);
        if (rank == 0) for (int i = 0; i < k; i++) all[i] = GetI();
        int x;
        MPI_Scatter(all.data(), 1, MPI_INT, &x, 1, MPI_INT, 0, even_comm);
        Put(x);
        MPI_Comm_free(&even_comm);
    }
    MPI_Group_free(&even_group);
    MPI_Group_free(&world_group);
    // ----------------------------------------

    Finish();
    return 0;
}
