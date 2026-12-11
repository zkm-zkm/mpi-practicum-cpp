# -*- coding: utf-8 -*-
"""3–5-модуль тапсырмаларын дайын деректермен іске қосып, outputs/ бумасына жазу."""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
MPIEXEC = r"C:\Program Files\Microsoft MPI\Bin\mpiexec.exe"

# (бума, тапсырма, K, енгізу) – енгізу 0-процестен бастап процестер ретімен
RUNS = [
    ("module3", "MPIBegin49", 4, "5 2.5 8 -1 3 7 4 6 0.5  3 4 1 2 9 -2 5 7 1  6 1.5 2 0 4 3 -3 8 2  4 3 5 1 2 1 6 -4 3"),
    ("module3", "MPIBegin50", 4, "5 2 8 -1 3 7 4 6 0  3 9 1 2 9 -2 5 7 1  6 1 2 0 4 3 10 8 2  4 9 5 1 2 1 6 9 3"),
    ("module3", "MPIBegin54", 4, "1 5 3 7 2 8 4 6  4 2 6 1 9 3 5 0  2 8 1 5 3 4 7 2  3 1 4 9 1 6 2 8"),
    ("module3", "MPIBegin57", 4, "5 2 8 -1 3 7 4 6 0  3 9 1 2 9 -2 5 7 1  6 1 2 0 4 3 10 8 2  4 9 5 1 2 1 6 9 3"),
    ("module3", "MPIBegin60", 4, "10 20 30  -1 -2 -3  7 8 9"),
    ("module3", "MPIBegin63", 4, "1.5 10 11  2,5 20 21  -3.25 30 31"),
    ("module3", "MPIBegin65", 4, "1 2 0.5  3 4 1.5 5 6 2.5  7 8 3.5 9 10 4.5 11 12 5.5"),
    ("module3", "MPIBegin66", 4, "10 20 30 40 1.1 2.2 3.3 4.4"),
    ("module3", "MPIBegin70", 4, "1.5 10  2.5 20 21  3.5 30 31 32"),
    ("module4", "MPIBegin32", 5, "3.5 -1.25 7 0.5 2.75"),
    ("module4", "MPIBegin35", 4, "10.5 20.5 30.5 40.5"),
    ("module4", "MPIBegin39", 4, "11 12 13 14 15 16"),
    ("module4", "MPIBegin41", 3, "1 2 3 4  5 6 7 8  9 10 11 12"),
    ("module4", "MPIBegin43", 4, "11 12 13 14  21 22 23 24  31 32 33 34  41 42 43 44"),
    ("module4", "MPIBegin47", 4, "1 2 3 4 5  11 12 13 14 15  21 22 23 24 25  31 32 33 34 35"),
    ("module4", "MPIBegin71", 5, "100 200 300"),
    ("module4", "MPIBegin74", 5, "3 5 7  1 6 8  4 2 9"),
    ("module4", "MPIBegin76", 6, "3 1.5 2.5 3.5  1 0 1 0 0 1"),
    ("module4", "MPIBegin79", 5, "1 2.5  0  1 -1.5  1 4  0"),
    ("module4", "MPIBegin81", 5, "1 2.5  0  1 -1.5  1 4  0"),
    ("module5", "MPIBegin83", 6, "4 3"),
    ("module5", "MPIBegin88", 9, "10 11 12  20 21 22  30 31 32"),
    ("module5", "MPIBegin92", 8, "1 2 3 4 5 6 7 8"),
    ("module5", "MPIBegin93", 7, "2 3  0 0  1 2  2 1  -1 0  0 3  1 -1"),
    ("module5", "MPIBegin97", 12, "1 2 3 4 5 6 7 8 9 10 11 12"),
    ("module5", "MPIBegin98", 7, "5 11 12 13 14 15 16"),
]

env = dict(os.environ, PT_ECHO="1")
only = sys.argv[1:]
for mod, name, k, inp in RUNS:
    if only and name not in only:
        continue
    exe = os.path.join(HERE, mod, name + ".exe")
    p = subprocess.run([MPIEXEC, "-n", str(k), exe], input=("\n".join(inp.split()) + "\n").encode(),
                       capture_output=True, env=env, timeout=120)
    out = p.stdout.decode("utf-8", "replace").replace("\r\n", "\n")
    path = os.path.join(HERE, "outputs", f"{name}_K{k}.txt")
    open(path, "w", encoding="utf-8").write(out)
    print(f"===== {name} K={k} (exit {p.returncode})")
    print(out[out.find("НӘТИЖЕ"):] if "НӘТИЖЕ" in out else out[-1500:])
    if p.stderr: print("STDERR:", p.stderr.decode("utf-8", "replace")[:800])
