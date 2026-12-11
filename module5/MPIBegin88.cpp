// MPIBegin88 (5-модуль, 19-нұсқа)
// Процестер саны үшке еселі: K = 3N, N > 1. 0, 1 және 2-процестерде N бүтін саннан
// берілген. Барлық процестер үшін N × 3 өлшемді матрица түріндегі декарттық топологияны
// анықтау, содан кейін MPI_Cart_sub функциясымен процестер матрицасын үш бір өлшемді
// бағанға бөлу (0, 1, 2-процестер – сәйкес бағандардың бас процестері). Бір коллективтік
// операцияны пайдаланып, әр бағанның бас процесінен сол бағанның барлық процестеріне бір
// бастапқы саннан жіберу және әр процесте алынған санды шығару.
#include "pt.h"
#include <iostream>
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin88",
          "K = 3N (N > 1). 0, 1, 2-процестерде N бүтін сан. N x 3 декарттық тор,\n"
          "MPI_Cart_sub арқылы 3 бағанға бөлу, MPI_Scatter арқылы баған ішінде тарату.", 6);
    if (size % 3 != 0) {
        if (rank == 0) std::cout << "Процестер саны 3-ке еселі болуы керек (6, 9, 12).\n";
        MPI_Finalize(); return 0;
    }

    int N = size / 3;
    Input([N](int r, Asker& in) {
        if (r < 3) for (int i = 1; i <= N; i++) in.i(std::to_string(i) + "-бүтін сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = size / 3;
    int dims[2] = {n, 3}, periods[2] = {0, 0};
    MPI_Comm cart, col;
    MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 0, &cart);
    int remain[2] = {1, 0};                 // 1-өлшем (жолдар) сақталады → бағандар
    MPI_Cart_sub(cart, remain, &col);       // 0, 1, 2-процестер бағандарда 0-рангті

    std::vector<int> data(n);
    if (rank < 3) for (int i = 0; i < n; i++) data[i] = GetI();
    int x;
    MPI_Scatter(data.data(), 1, MPI_INT, &x, 1, MPI_INT, 0, col);
    Put(x);
    MPI_Comm_free(&col);
    MPI_Comm_free(&cart);
    // ----------------------------------------

    Finish();
    return 0;
}
