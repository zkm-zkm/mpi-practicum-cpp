// MPIBegin57 (3-модуль, 19-нұсқа)
// Әр процесте K + 5 бүтін саннан тұратын жиын берілген. MPI_Scan функциясын
// пайдаланып, R рангті процесте (R = 0, …, K−1) 0-ден R-ге дейінгі рангті процестердің
// жиындарындағы реттік нөмірі бірдей элементтердің максимумдарын табу және шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin57",
          "Әр процесте K + 5 бүтін сан. MPI_Scan (MPI_MAX) арқылы R процесінде 0..R\n"
          "процестерінің жиындары бойынша элементтік максимумдарды табу және шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        for (int i = 1; i <= K + 5; i++) in.i(std::to_string(i) + "-бүтін сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = size + 5;
    std::vector<int> a(n), res(n);
    for (int i = 0; i < n; i++) a[i] = GetI();
    MPI_Scan(a.data(), res.data(), n, MPI_INT, MPI_MAX, MPI_COMM_WORLD);
    for (int i = 0; i < n; i++) Put(res[i]);
    // ----------------------------------------

    Finish();
    return 0;
}
