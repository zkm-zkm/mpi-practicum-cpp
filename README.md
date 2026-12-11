# ⚡ MPI Parallel Programming Practicum (C++)

[English](#english) · [Русский](#русский) · [Қазақша](#қазақша)

🌐 **Documentation site:** https://zkm-zkm.github.io/mpi-practicum-cpp/

**Stack:** C++17 · MPI (Microsoft MPI) · g++ (MinGW-w64) · PowerShell · Python

36 parallel programming tasks solved with MPI, organised into 5 modules — from basic process communication to collective operations, communicators and virtual topologies.

---

## English

### What's inside
| Module | Topic | Tasks |
|---|---|---|
| `module1` | Processes and ranks, parallel execution | MPIBegin4, 5 |
| `module2` | Point-to-point communication (`MPI_Send` / `MPI_Recv`, `MPI_Probe`, `MPI_Get_count`, `MPI_Sendrecv_replace`) | 8 tasks |
| `module3` | Collective reductions and data packing (`MPI_Reduce`, `MPI_Scan`, `MPI_Gatherv`, `MPI_Pack` / `MPI_Unpack`, `MPI_Type_create_struct`) | 9 tasks |
| `module4` | Collective distribution and communicators (`MPI_Scatter(v)`, `MPI_Allgather`, `MPI_Alltoallv`, `MPI_Comm_split`, `MPI_Comm_create`, groups) | 11 tasks |
| `module5` | Virtual topologies (`MPI_Cart_create`, `MPI_Cart_sub`, `MPI_Cart_shift`, `MPI_Graph_create`) | 6 tasks |

- `common/pt.h` — a small I/O framework I wrote: under `mpiexec` only process 0 has keyboard input, so the helper reads input for every rank on process 0, distributes it through a separate communicator, and prints all results in rank order. It uses a duplicated communicator, so it never interferes with the task's own messages.
- `outputs/` — real program outputs for each task with different numbers of processes.
- `docs/index.html` — a self-contained documentation page with every task, its solution and sample runs.
- `run_module*.ps1`, `run_tests_345.py` — automated runs with prepared input data.

### Build & run (Windows)
Requires [Microsoft MPI](https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi) (runtime + SDK) and g++.
```powershell
.\build_all.ps1                 # compile all tasks
.\run_module3.ps1               # run every task of module 3 with prepared data
.\run_module3.ps1 MPIBegin49    # run one task
```
Manual:
```powershell
g++ -std=c++17 -O2 module3\MPIBegin49.cpp -o MPIBegin49.exe -I common -I "%MSMPI_INC%" -L "%MSMPI_LIB64%" -lmsmpi
mpiexec -n 4 MPIBegin49.exe
```

---

## Русский

36 задач по параллельному программированию на MPI, разбитых на 5 модулей: от обмена сообщениями между процессами до коллективных операций, коммуникаторов и виртуальных топологий.

- **Модуль 1** — процессы и ранги; **2** — точечные обмены (`MPI_Send/Recv`, `MPI_Probe`); **3** — редукции и упаковка данных (`Reduce`, `Scan`, `Gatherv`, `Pack`, структурные типы); **4** — рассылка данных и коммуникаторы (`Scatterv`, `Allgather`, `Alltoallv`, `Comm_split`, группы); **5** — виртуальные топологии (декартова и графовая).
- `common/pt.h` — собственный вспомогательный модуль ввода-вывода: при `mpiexec` клавиатура доступна только процессу 0, поэтому он считывает данные для всех процессов, рассылает их через отдельный коммуникатор и выводит результаты по порядку рангов.
- `outputs/` — реальные результаты запусков, `docs/index.html` — страница с описанием и решением каждой задачи.

**Запуск:** установите Microsoft MPI и g++, затем `.\build_all.ps1` и `.\run_module1.ps1` … `.\run_module5.ps1`.

---

## Қазақша

MPI технологиясы бойынша 5 модульге бөлінген 36 параллель бағдарламалау тапсырмасы: процестер арасындағы хабарламалардан бастап, коллективтік операциялар, коммуникаторлар және виртуалды топологияларға дейін.

- **1-модуль** — процестер мен рангтер; **2** — нүктелік алмасу (`MPI_Send/Recv`, `MPI_Probe`); **3** — редукция және деректерді буып-түю (`Reduce`, `Scan`, `Gatherv`, `Pack`, құрылымдық типтер); **4** — деректерді тарату және коммуникаторлар (`Scatterv`, `Allgather`, `Alltoallv`, `Comm_split`, топтар); **5** — виртуалды топологиялар (декарттық және графтық).
- `common/pt.h` — өзім жазған енгізу-шығару модулі: `mpiexec` кезінде пернетақта тек 0-процесске қолжетімді, сондықтан ол барлық процестің деректерін оқып, жеке коммуникатор арқылы таратады және нәтижелерді ранг ретімен шығарады.
- `outputs/` — нақты іске қосу нәтижелері, `docs/index.html` — әр тапсырманың сипаттамасы мен шешімі бар бет.

**Іске қосу:** Microsoft MPI мен g++ орнатып, `.\build_all.ps1`, содан кейін `.\run_module1.ps1` … `.\run_module5.ps1`.
