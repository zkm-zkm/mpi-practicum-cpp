// MPIBegin66 (3-модуль, 19-нұсқа)
// Бас процесте екі жиын берілген: біріншісі K бүтін, екіншісі K нақты саннан тұрады
// (K – процестер саны). MPI_Pack және MPI_Unpack орау функцияларын және бір
// коллективтік жіберу операциясын пайдаланып, барлық деректерді бас процестен
// бағынышты процестерге жіберу және оларды бағынышты процестерде сол ретпен шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin66",
          "Бас процесте K бүтін және K нақты сан. MPI_Pack/MPI_Unpack және MPI_Bcast арқылы\n"
          "барлық деректерді бағынышты процестерге жіберіп, сол ретпен шығару.", 2);

    int K = size;
    Input([K](int r, Asker& in) {
        if (r == 0) {
            for (int i = 1; i <= K; i++) in.i(std::to_string(i) + "-бүтін сан");
            for (int i = 1; i <= K; i++) in.d(std::to_string(i) + "-нақты сан");
        }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    std::vector<int> ints(size);
    std::vector<double> reals(size);

    // буфер өлшемі барлық процестерде бірдей есептеледі (K белгілі)
    int s1, s2;
    MPI_Pack_size(size, MPI_INT, MPI_COMM_WORLD, &s1);
    MPI_Pack_size(size, MPI_DOUBLE, MPI_COMM_WORLD, &s2);
    int bufsize = s1 + s2, pos = 0;
    std::vector<char> buf(bufsize);

    if (rank == 0) {
        for (int i = 0; i < size; i++) ints[i] = GetI();
        for (int i = 0; i < size; i++) reals[i] = GetD();
        MPI_Pack(ints.data(), size, MPI_INT, buf.data(), bufsize, &pos, MPI_COMM_WORLD);
        MPI_Pack(reals.data(), size, MPI_DOUBLE, buf.data(), bufsize, &pos, MPI_COMM_WORLD);
    }
    MPI_Bcast(&pos, 1, MPI_INT, 0, MPI_COMM_WORLD);                 // оралған байт саны
    MPI_Bcast(buf.data(), pos, MPI_PACKED, 0, MPI_COMM_WORLD);       // оралған деректер
    if (rank > 0) {
        int p = 0;
        MPI_Unpack(buf.data(), bufsize, &p, ints.data(), size, MPI_INT, MPI_COMM_WORLD);
        MPI_Unpack(buf.data(), bufsize, &p, reals.data(), size, MPI_DOUBLE, MPI_COMM_WORLD);
        for (int i = 0; i < size; i++) Put(ints[i]);
        for (int i = 0; i < size; i++) Put(reals[i]);
    }
    // ----------------------------------------

    Finish();
    return 0;
}
