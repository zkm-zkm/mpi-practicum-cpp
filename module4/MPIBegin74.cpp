// MPIBegin74 (4-модуль, 19-нұсқа)
// Әр жұп рангті процесте (бас процесті қоса) үш нақты саннан тұратын жиын берілген.
// Жаңа коммуникаторды және бір коллективтік редукция операциясын пайдаланып, реттік
// нөмірі бірдей элементтердің минимумдарын табу және оларды бас процесте шығару.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin74",
          "Әр жұп рангті процесте 3 нақты сан. Жұп процестер коммуникаторын құрып,\n"
          "MPI_Reduce (MPI_MIN) арқылы элементтік минимумдарды бас процесте шығару.");

    Input([](int r, Asker& in) {
        if (r % 2 == 0) for (int i = 1; i <= 3; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    // жұп процестер color = 0 тобына, тақ процестер ешбір коммуникаторға кірмейді
    MPI_Comm even_comm;
    MPI_Comm_split(MPI_COMM_WORLD, rank % 2 == 0 ? 0 : MPI_UNDEFINED, rank, &even_comm);

    if (even_comm != MPI_COMM_NULL) {
        double a[3], res[3];
        for (int i = 0; i < 3; i++) a[i] = GetD();
        MPI_Reduce(a, res, 3, MPI_DOUBLE, MPI_MIN, 0, even_comm);   // 0 – жаңа коммуникатордағы ранг
        if (rank == 0) Put(res[0], res[1], res[2]);
        MPI_Comm_free(&even_comm);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
