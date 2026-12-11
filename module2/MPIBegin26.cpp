// MPIBegin26 (2-модуль, 19-нұсқа)
// Әр бағынышты процесте нақты A саны және оның реттік нөмірі N (бүтін) берілген;
// барлық N нөмірлері 1-ден K-1-ге дейінгі бүтін сандарды қамтиды. A сандарын бас
// процеске жіберіп, N нөмірлерінің өсу ретімен шығару. N нөмірін MPI_Send
// функциясының msgtag параметрі ретінде беру.
#include "pt.h"
#include <set>
using namespace pt;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin26",
          "Бағынышты процестерде нақты A және оның нөмірі N (1..K-1, қайталанбайды).\n"
          "A сандарын бас процеске N-ді msgtag ретінде беріп жіберу, N өсу ретімен шығару.", 2);

    std::set<int> used;
    Input([&](int r, Asker& in) {
        if (r == 0) return;
        in.d("A (нақты сан)");
        int n = in.i("N (реттік нөмір, 1.." + std::to_string(pt::size - 1) + ")", 1, pt::size - 1,
                     [&](int x) { return used.count(x) == 0; }, "Бұл нөмір бұрын берілген.");
        used.insert(n);
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        MPI_Status s;
        for (int n = 1; n < size; n++) {       // тег = нөмір, нөмірдің өсу ретімен
            double b;
            MPI_Recv(&b, 1, MPI_DOUBLE, MPI_ANY_SOURCE, n, MPI_COMM_WORLD, &s);
            Put(b);
        }
    } else {
        double a = GetD();
        int n = GetI();
        MPI_Send(&a, 1, MPI_DOUBLE, 0, n, MPI_COMM_WORLD);   // msgtag = N
    }
    // ----------------------------------------

    Finish();
    return 0;
}
