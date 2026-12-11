// MPIBegin70 (3-модуль, 19-нұсқа)
// Әр бағынышты процесте бір нақты және R бүтін саннан тұратын жиын берілген (R – процестің
// рангі: 1-процесте бір бүтін сан, 2-процесте екі бүтін сан, т.с.с.). Орау функцияларын
// және бір жіберу/қабылдау функциясын пайдаланып, барлық деректерді бас процеске жіберу
// және оларды жіберуші рангтерінің өсу ретімен шығару.
#include "pt.h"
#include <vector>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin70",
          "R рангті бағынышты процесте бір нақты және R бүтін сан. MPI_Pack + MPI_Send /\n"
          "MPI_Recv + MPI_Unpack арқылы бас процеске жіберіп, рангтер ретімен шығару.", 2);

    Input([](int r, Asker& in) {
        if (r > 0) {
            in.d("нақты сан");
            for (int i = 1; i <= r; i++) in.i(std::to_string(i) + "-бүтін сан");
        }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // ең үлкен хабарлама: 1 нақты + (K−1) бүтін
    int s1, s2;
    MPI_Pack_size(1, MPI_DOUBLE, MPI_COMM_WORLD, &s1);
    MPI_Pack_size(size - 1, MPI_INT, MPI_COMM_WORLD, &s2);
    int bufsize = s1 + s2;
    std::vector<char> buf(bufsize);

    if (rank > 0) {
        double a = GetD();
        std::vector<int> n(rank);
        for (int i = 0; i < rank; i++) n[i] = GetI();
        int pos = 0;
        MPI_Pack(&a, 1, MPI_DOUBLE, buf.data(), bufsize, &pos, MPI_COMM_WORLD);
        MPI_Pack(n.data(), rank, MPI_INT, buf.data(), bufsize, &pos, MPI_COMM_WORLD);
        MPI_Send(buf.data(), pos, MPI_PACKED, 0, 0, MPI_COMM_WORLD);
    } else {
        for (int r = 1; r < size; r++) {
            MPI_Status s;
            MPI_Recv(buf.data(), bufsize, MPI_PACKED, r, 0, MPI_COMM_WORLD, &s);
            int pos = 0; double a;
            std::vector<int> n(r);                        // r процесінде r бүтін сан
            MPI_Unpack(buf.data(), bufsize, &pos, &a, 1, MPI_DOUBLE, MPI_COMM_WORLD);
            MPI_Unpack(buf.data(), bufsize, &pos, n.data(), r, MPI_INT, MPI_COMM_WORLD);
            Put(a);
            for (int i = 0; i < r; i++) Put(n[i]);
            if (r < size - 1) Put("|");
        }
    }
    // ----------------------------------------

    Finish();
    return 0;
}
