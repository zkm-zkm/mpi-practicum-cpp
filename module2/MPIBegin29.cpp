// MPIBegin29 (2-модуль, 19-нұсқа)
// Әр бағынышты процесте екі бүтін T, N саны және N саннан тұратын жиын берілген.
// T = 0 немесе 1. T = 0 болса жиын бүтін сандардан, T = 1 болса нақты сандардан тұрады.
// Жиындарды бас процеске жіберіп, алынған сандарды жіберуші процестердің рангтерінің
// өсу ретімен шығару. Сан типі туралы ақпарат (T) MPI_Send-тің msgtag параметрі
// арқылы беріледі, ал оны алу үшін MPI_Probe (MPI_ANY_TAG параметрімен) қолданылады.
#include "pt.h"
using namespace pt;

const int MAXN = 100;

int main(int argc, char** argv) {
    Start(&argc, &argv, "MPIBegin29",
          "Бағынышты процестерде T (0/1), N және N сан (T=0 — бүтін, T=1 — нақты).\n"
          "Жиындарды бас процеске T-ны msgtag ретінде беріп жіберу; бас процесте MPI_Probe\n"
          "(MPI_ANY_TAG) арқылы типті анықтап, рангтердің өсу ретімен шығару.", 2);

    Input([](int r, Asker& in) {
        if (r == 0) return;
        int t = in.i("T (0 — бүтін, 1 — нақты)", 0, 1);
        int n = in.i("N (сандар саны, > 0)", 1, MAXN);
        for (int k = 1; k <= n; k++) {
            std::string w = "сан №" + std::to_string(k);
            if (t == 0) in.i(w + " (бүтін)"); else in.d(w + " (нақты)");
        }
    });

    // ---------- Тапсырманың шешімі ----------
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    if (rank == 0) {
        for (int i = 1; i < size; i++) {               // рангтердің өсу ретімен
            MPI_Status s;
            MPI_Probe(i, MPI_ANY_TAG, MPI_COMM_WORLD, &s); // хабарламаны алдын ала тексеру
            int cnt;
            if (s.MPI_TAG == 0) {                       // T = 0: бүтін сандар
                int b[MAXN];
                MPI_Get_count(&s, MPI_INT, &cnt);
                MPI_Recv(b, cnt, MPI_INT, i, 0, MPI_COMM_WORLD, &s);
                for (int k = 0; k < cnt; k++) Put(b[k]);
            } else {                                    // T = 1: нақты сандар
                double b[MAXN];
                MPI_Get_count(&s, MPI_DOUBLE, &cnt);
                MPI_Recv(b, cnt, MPI_DOUBLE, i, 1, MPI_COMM_WORLD, &s);
                for (int k = 0; k < cnt; k++) Put(b[k]);
            }
        }
    } else {
        int t = GetI(), n = GetI();
        if (t == 0) {
            int a[MAXN];
            for (int k = 0; k < n; k++) a[k] = GetI();
            MPI_Send(a, n, MPI_INT, 0, 0, MPI_COMM_WORLD);     // msgtag = T = 0
        } else {
            double a[MAXN];
            for (int k = 0; k < n; k++) a[k] = GetD();
            MPI_Send(a, n, MPI_DOUBLE, 0, 1, MPI_COMM_WORLD);  // msgtag = T = 1
        }
    }
    // ----------------------------------------

    Finish();
    return 0;
}
