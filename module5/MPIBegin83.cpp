// MPIBegin83 (5-модуль, 19-нұсқа)
// Бас процесте бүтін N (> 1) саны берілген, процестер саны K N-ге бөлінеді. N санын
// барлық процестерге жіберу, содан кейін MPI_Cart_create функциясымен барлық процестер
// үшін N × K/N өлшемді екі өлшемді тор (матрица) түріндегі декарттық топологияны анықтау
// (процестердің нөмірленуі өзгермейді). MPI_Cart_coords функциясымен әр процестің жаңа
// топологиядағы координаталарын шығару.
#include "pt.h"
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin83",
          "Бас процесте N > 1 (K N-ге бөлінеді). N-ді таратып, MPI_Cart_create арқылы\n"
          "N x K/N декарттық торын құру; MPI_Cart_coords арқылы координаталарды шығару.", 2);

    int K = size;
    Input([K](int r, Asker& in) {
        if (r == 0) in.i("N (> 1, K-ның бөлгіші)", 2, K, [K](int v) { return K % v == 0; },
                         "K = " + std::to_string(K) + " саны N-ге бөлінуі керек.");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int N = 0;
    if (rank == 0) N = GetI();
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int dims[2] = {N, size / N}, periods[2] = {0, 0};
    MPI_Comm cart;
    MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 0, &cart);   // reorder = 0
    int coords[2];
    MPI_Cart_coords(cart, rank, 2, coords);
    Put(coords[0], coords[1]);
    MPI_Comm_free(&cart);
    // ----------------------------------------

    Finish();
    return 0;
}
