// MPIBegin39 (4-модуль, 19-нұсқа)
// Бас процесте K + 2 саннан тұратын жиын берілген. MPI_Scatterv функциясын пайдаланып,
// әр процеске үш саннан жіберу: R рангті процеске нөмірлері R + 1-ден R + 3-ке дейінгі
// сандар жіберіледі (0-процеске алғашқы үш сан, 1-процеске екіншіден төртіншіге дейінгі
// сандар, т.с.с.). Әр процесте алынған сандарды шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin39",
          "Бас процесте K + 2 нақты сан. MPI_Scatterv арқылы R процесіне R+1..R+3 нөмірлі\n"
          "сандарды (қабаттасатын үштіктер) тарату және шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        if (r == 0) for (int i = 1; i <= K + 2; i++) in.d(std::to_string(i) + "-сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    std::vector<double> all(size + 2);
    if (rank == 0) for (int i = 0; i < size + 2; i++) all[i] = GetD();
    std::vector<int> counts(size, 3), displs(size);
    for (int r = 0; r < size; r++) displs[r] = r;   // үштіктер бір элементке ығысады
    double b[3];
    MPI_Scatterv(all.data(), counts.data(), displs.data(), MPI_DOUBLE,
                 b, 3, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    Put(b[0], b[1], b[2]);
    // ----------------------------------------

    Finish();
    return 0;
}
