// MPIBegin41 (4-модуль, 19-нұсқа)
// Әр процесте төрт бүтін сан берілген. MPI_Allgather функциясын пайдаланып, бұл
// сандарды барлық процестерге жіберу және әр процесте жіберуші рангтерінің өсу ретімен
// шығару (осы процестің өз сандарын қоса).
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin41",
          "Әр процесте 4 бүтін сан. MPI_Allgather арқылы барлық сандарды әр процеске жинап,\n"
          "рангтердің өсу ретімен шығару.");

    Input([](int r, Asker& in) {
        for (int i = 1; i <= 4; i++) in.i(std::to_string(i) + "-бүтін сан");
    });

    // ---------- Тапсырманың шешімі ----------
    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int a[4];
    for (int i = 0; i < 4; i++) a[i] = GetI();
    std::vector<int> all(4 * size);
    MPI_Allgather(a, 4, MPI_INT, all.data(), 4, MPI_INT, MPI_COMM_WORLD);
    for (int i = 0; i < 4 * size; i++) Put(all[i]);
    // ----------------------------------------

    Finish();
    return 0;
}
