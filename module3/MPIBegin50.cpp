// MPIBegin50 (3-модуль, 19-нұсқа)
// Әр процесте K + 5 бүтін саннан тұратын жиын берілген. MPI_Reduce функциясын
// MPI_MAXLOC операциясымен пайдаланып, реттік нөмірі бірдей элементтердің ең үлкенін
// және оны қамтитын процестің рангін табу. Бас процесте алдымен барлық максимумдарды,
// содан кейін оларды қамтитын процестердің рангтерін шығару.
#include "pt.h"
#include <vector>
using namespace pt;

struct IntInt { int value; int rank; };   // MPI_2INT типіне сәйкес құрылым

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin50",
          "Әр процесте K + 5 бүтін сан. MPI_Reduce (MPI_MAXLOC) арқылы реттік нөмірі бірдей\n"
          "элементтердің максимумдарын және оларды қамтитын процестердің рангтерін табу.\n"
          "Бас процесте алдымен максимумдарды, содан кейін рангтерді шығару.");

    int K = size;
    Input([K](int r, Asker& in) {
        for (int i = 1; i <= K + 5; i++) in.i(std::to_string(i) + "-бүтін сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int n = size + 5;
    std::vector<IntInt> a(n), res(n);
    for (int i = 0; i < n; i++) { a[i].value = GetI(); a[i].rank = rank; }
    MPI_Reduce(a.data(), res.data(), n, MPI_2INT, MPI_MAXLOC, 0, MPI_COMM_WORLD);
    if (rank == 0) {
        for (int i = 0; i < n; i++) Put(res[i].value);
        Put("|");
        for (int i = 0; i < n; i++) Put(res[i].rank);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
