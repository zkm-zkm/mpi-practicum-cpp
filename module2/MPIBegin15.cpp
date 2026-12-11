// MPIBegin15 (2-модуль, 19-нұсқа)
// Әр бағынышты процесте бүтін N саны берілген: бір процесте N > 0, қалғандарында N = 0.
// N > 0 болатын процесте N саннан тұратын жиын да берілген. Бұл жиынды бас процеске
// жіберіп, бас процесте алынған сандарды және оларды жіберген процестің рангін шығару.
// Қабылдау кезінде MPI_ANY_SOURCE параметрі қолданылады.
#include "pt.h"
using namespace pt;

const int MAXN = 100;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin15",
          "Бағынышты процестерде N берілген: тек біреуінде N > 0 (және N сан), қалғанында N = 0.\n"
          "Жиынды бас процеске жіберіп, сандарды және жіберуші рангін шығару (MPI_ANY_SOURCE).", 2);

    bool given = false;  // N > 0 бұрын енгізілді ме
    Input([&](int r, Asker& in) {
        if (r == 0) return;
        int lo = 0, hi = MAXN;
        if (given) hi = 0;                       // N > 0 тек бір процесте
        else if (r == pt::size - 1) lo = 1;     // соңғы процесс — әлі ешкімде жоқ болса
        std::string hint = given ? "N (= 0, себебі N > 0 басқа процесте)" :
                           (lo == 1 ? "N (> 0)" : "N (0 немесе > 0)");
        int n = in.i(hint, lo, hi);
        if (n > 0) {
            given = true;
            for (int k = 1; k <= n; k++) in.d("сан №" + std::to_string(k));
        }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (rank == 0) {
        double b[MAXN];
        MPI_Status s;
        MPI_Recv(b, MAXN, MPI_DOUBLE, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &s);
        int cnt;
        MPI_Get_count(&s, MPI_DOUBLE, &cnt);     // нақты қанша сан келді
        for (int k = 0; k < cnt; k++) Put(b[k]);
        Put("| ранг:", s.MPI_SOURCE);            // жіберуші процестің рангі
    } else {
        int n = GetI();
        if (n > 0) {
            double a[MAXN];
            for (int k = 0; k < n; k++) a[k] = GetD();
            MPI_Send(a, n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
        }
    }
    // ----------------------------------------

    Finish();
    return 0;
}
