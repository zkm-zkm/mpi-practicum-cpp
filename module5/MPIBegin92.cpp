// MPIBegin92 (5-модуль, 19-нұсқа)
// Процестер саны K = 8 немесе 12, әр процесте нақты сан берілген. Барлық процестер
// үшін 2 × 2 × K/4 өлшемді үш өлшемді тор түріндегі декарттық топологияны анықтау
// (нөмірлену өзгермейді). Торды K/4 дана 2 × 2 матрица ретінде қарастырып (бір
// матрицаға үшінші координатасы бірдей процестер кіреді), оны осы матрицаларға бөлу.
// Бір коллективтік редукция операциясын пайдаланып, әр матрица үшін бастапқы сандардың
// қосындысын табу және оны сәйкес матрицаның әр процесінде шығару.
#include "pt.h"
#include <iostream>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin92",
          "K = 8 немесе 12, әр процесте нақты сан. 2 x 2 x K/4 декарттық тор,\n"
          "MPI_Cart_sub арқылы 2 x 2 матрицаларға бөлу, MPI_Allreduce (MPI_SUM).", 8);
    if (size != 8 && size != 12) {
        if (rank == 0) std::cout << "Процестер саны 8 немесе 12 болуы керек.\n";
        MPI_Finalize(); return 0;
    }

    Input([](int r, Asker& in) { in.d("нақты сан"); });

    // ---------- Тапсырманың шешімі ----------
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int dims[3] = {2, 2, size / 4}, periods[3] = {0, 0, 0};
    MPI_Comm cart, mat;
    MPI_Cart_create(MPI_COMM_WORLD, 3, dims, periods, 0, &cart);
    int remain[3] = {1, 1, 0};              // алғашқы екі өлшем сақталады → 2 x 2 матрицалар
    MPI_Cart_sub(cart, remain, &mat);

    double a = GetD(), sum;
    MPI_Allreduce(&a, &sum, 1, MPI_DOUBLE, MPI_SUM, mat);
    Put(sum);
    MPI_Comm_free(&mat);
    MPI_Comm_free(&cart);
    // ----------------------------------------

    Finish();
    return 0;
}
