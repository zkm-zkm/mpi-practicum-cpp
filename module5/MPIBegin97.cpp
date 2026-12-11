// MPIBegin97 (5-модуль, 19-нұсқа)
// Процестер саны K = 8 немесе 12, әр процесте нақты сан берілген. Барлық процестер
// үшін 2 × 2 × K/4 өлшемді үш өлшемді декарттық торды анықтау (нөмірлену өзгермейді).
// Торды үшінші координатаның өсу ретімен реттелген K/4 дана 2 × 2 матрица ретінде
// қарастырып, әр матрицаның процестеріндегі деректерді келесі матрицаның сәйкес
// процестеріне циклдік жылжыту (соңғы матрицадан – біріншіге). Жіберуші және қабылдаушы
// рангтерді MPI_Cart_shift арқылы анықтап, жіберуді MPI_Sendrecv_replace арқылы орындау.
// Барлық процестерде алынған деректерді шығару.
#include "pt.h"
#include <iostream>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin97",
          "K = 8 немесе 12, әр процесте нақты сан. 2 x 2 x K/4 декарттық тор (3-өлшем\n"
          "периодты); MPI_Cart_shift + MPI_Sendrecv_replace арқылы келесі матрицаға\n"
          "циклдік жылжыту.", 8);
    if (size != 8 && size != 12) {
        if (rank == 0) std::cout << "Процестер саны 8 немесе 12 болуы керек.\n";
        MPI_Finalize(); return 0;
    }

    Input([](int r, Asker& in) { in.d("нақты сан"); });

    // ---------- Тапсырманың шешімі ----------
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int dims[3] = {2, 2, size / 4}, periods[3] = {0, 0, 1};   // 3-өлшем бойынша циклдік
    MPI_Comm cart;
    MPI_Cart_create(MPI_COMM_WORLD, 3, dims, periods, 0, &cart);
    int src, dst;
    MPI_Cart_shift(cart, 2, 1, &src, &dst);   // 3-өлшем бойынша +1 ығысу
    double a = GetD();
    MPI_Status s;
    MPI_Sendrecv_replace(&a, 1, MPI_DOUBLE, dst, 0, src, 0, cart, &s);
    Put(a);
    MPI_Comm_free(&cart);
    // ----------------------------------------

    Finish();
    return 0;
}
