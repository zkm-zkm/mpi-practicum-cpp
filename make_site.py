# -*- coding: utf-8 -*-
"""MPI практикумы (5 модуль) және СӨЖ2 бойынша бір беттік сайт құрастыру → docs/index.html"""
import glob, html, os, re

HERE = os.path.dirname(os.path.abspath(__file__))
SOJ = os.path.join(os.path.dirname(HERE), "SOJ2_MPI")
E = html.escape

MODULES = [
    (1, "Параллель режимде бағдарламаларды орындау",
     "Процестер, рангтер, коммуникатор. Әр процестің әрекеті оның рангіне байланысты.",
     [("Процестер және олардың рангтері", [4, 5])],
     [("MPI кітапханасының стандарты қай тіл үшін анықталмаған?", "(4) Basic"),
      ("Барлық процестерді қамтитын коммуникатор", "(3) MPI_COMM_WORLD"),
      ("Параллель режимді тексеретін функция", "(2) MPI_Initialized"),
      ("MPICH-те даналарды іске қосатын бағдарлама", "(1) MPIRun.exe"),
      ("Ортадан іске қосылған дана не істемейді?", "(3) Тапсырманы шешу операторларын орындамайды"),
      ("5 процеске деректер болса, неше дана іске қосылады?", "(2) Дәл 6")]),
    (2, "Екі процесс арасында хабарламалар жіберу",
     "Нүкте-нүкте байланыс: MPI_Send, MPI_Recv, MPI_ANY_SOURCE, тегтер, MPI_Probe, MPI_Sendrecv_replace.",
     [("Жеке процестер арасында хабарлама алмасу", [7, 11, 15, 20, 21, 25, 26, 29])],
     [("«MPI error» қашан жазылады?", "(1) Бағынышты процесс қатып қалғанда"),
      ("«Выполнение задания прервано» қашан жазылады?", "(2) Бас процесс қатып қалғанда"),
      ("MPI_Send параметрлер саны", "(2) 6"),
      ("MPI_Recv параметрлер саны", "(3) 7"),
      ("Паскальда адрес алу символы", "(3) @"),
      ("C++ тілінде адрес алу символы", "(2) &")]),
    (3, "Коллективтік редукция операциялары және туынды типтер",
     "MPI_Reduce, MPI_Reduce_scatter, MPI_Scan; туынды типтер және MPI_Pack/MPI_Unpack.",
     [("Коллективтік редукция операциялары", [49, 50, 54, 57]),
      ("Туынды типтер және деректерді орау", [60, 63, 65, 66, 70])],
     [("Максимум мен оның нөмірін табатын операция", "(4) MPI_MAXLOC"),
      ("Стандарттағы редукция операцияларының саны", "(3) 12"),
      ("MPI_Allreduce параметрлер саны", "(2) 6"),
      ("MPI_DOUBLE_INT үшін MPI_Type_extent", "(3) 16"),
      ("Өрістер автоматты түзетілмейтін орта", "(3) Lazarus"),
      ("Түзету режимін қосатын директива", "(4) PackRecords")]),
    (4, "Коллективтік операциялар және жаңа коммуникаторлар құру",
     "Gather, Scatter(v), Allgather, Alltoall(v); MPI_Comm_group, MPI_Group_incl, MPI_Comm_create, MPI_Comm_split.",
     [("Коллективтік деректер жіберу", [32, 35, 39, 41, 43, 47]),
      ("Процестер топтары және коммуникаторлар", [71, 74, 76, 79, 81])],
     [("Бос коммуникатор", "(1) MPI_COMM_NULL"),
      ("MPI_Comm_split параметрлер саны", "(2) 4"),
      ("MPI_Comm_split туралы қате тұжырым", "(2) …бастапқыдан көп процесс"),
      ("Процесті ешбір коммуникаторға қоспайтын color", "(3) MPI_UNDEFINED"),
      ("MPI_Gather әрекеті", "(1) Барлық процестен бірдей санды элементті root-қа жинайды"),
      ("Паскальда динамикалық массив көрсеткіші", "(4) @data[0]")]),
    (5, "Виртуалды топологияларды пайдалану",
     "Декарттық тор (Cart_create, Cart_coords, Cart_rank, Cart_sub, Cart_shift) және граф топологиясы.",
     [("Виртуалды топологиялар", [83, 88, 92, 93, 97, 98])],
     [("MPI_Cart_create параметрлер саны", "(3) 6"),
      ("MPI_Scatter әрекеті", "(3) Көз-процестен бәріне бірдей санды элемент таратады"),
      ("PascalABC.NET-те екі нөлдік массив", "(3) new integer[2](0, 0)"),
      ("3×4×2 торын 4 жолға бөлетін Cart_sub жалаушалары", "(4) 0, 0, 1"),
      ("5 төбелі граф үшін index массиві", "(3) 4, 7, 10, 13, 16"),
      ("Толық 4 төбелі граф үшін edges", "(1) 1, 2, 3, 0, 2, 3, 0, 1, 3, 0, 1, 2")]),
]

PREFER = {"MPIBegin4": "K5", "MPIBegin5": "K4", "MPIBegin21": "K4", "MPIBegin76": "K6"}


def hl(code):
    """Қарапайым синтаксистік бояу: түсініктемелер, MPI атаулары, жолдар."""
    out = []
    for line in code.split("\n"):
        cpos = -1
        instr = False
        for i, ch in enumerate(line):
            if ch == '"' and (i == 0 or line[i - 1] != "\\"):
                instr = not instr
            if not instr and line.startswith("//", i):
                cpos = i; break
            if not instr and line.startswith("/*", i):
                cpos = i; break
        body, com = (line, "") if cpos < 0 else (line[:cpos], line[cpos:])
        b = E(body)
        b = re.sub(r"(&quot;.*?&quot;)", r'<i class="s">\1</i>', b)
        b = re.sub(r"\b(MPI_\w+)\b", r'<b class="m">\1</b>', b)
        b = re.sub(r"^(\s*#\w+)", r'<i class="p">\1</i>', b)
        if not com and re.match(r"^\s*\*", line) and not re.match(r"^\s*\*\s*\w+\s*[=;(]", line):
            out.append(f'<i class="c">{E(line)}</i>'); continue
        out.append(b + (f'<i class="c">{E(com)}</i>' if com else ""))
    return "\n".join(out)


def statement(src):
    lines = []
    for ln in src.split("\n")[1:]:
        if not ln.startswith("//"):
            break
        lines.append(ln[2:].strip())
    return " ".join(lines)


def funcs(src):
    body = src.split("Тапсырманың шешімі", 1)[-1]
    seen = []
    for f in re.findall(r"\b(MPI_[A-Z][a-z_]+[a-z]?)\s*\(", body):
        if f not in seen:
            seen.append(f)
    return seen


def console_part(txt):
    i = txt.find("ДЕРЕКТЕРДІ ЕНГІЗУ")
    if i < 0:
        i = txt.find("НӘТИЖЕ")
    return txt[i:].rstrip("=\n ").rstrip() if i >= 0 else txt


def task_html(mod, num):
    name = f"MPIBegin{num}"
    path = os.path.join(HERE, f"module{mod}", name + ".cpp")
    src = open(path, encoding="utf-8").read()
    outs = sorted(glob.glob(os.path.join(HERE, "outputs", name + "_K*.txt")))
    pick = [o for o in outs if PREFER.get(name, "") and o.endswith(PREFER[name] + ".txt")] or outs
    o = pick[0]
    k = re.search(r"_K(\d+)", o).group(1)
    con = console_part(open(o, encoding="utf-8").read())
    fs = funcs(src)
    chips = "".join(f"<span>{E(f)}</span>" for f in fs)
    return f'''<article class="task" id="t{num}" data-s="{E((name + ' ' + ' '.join(fs)).lower())}">
<header><h4>{name}</h4><span class="k">K = {k}</span><button class="solve" type="button" data-n="{num}">Шешу</button></header>
<p>{E(statement(src))}</p>
<div class="chips">{chips}</div>
<pre class="out"><code>&gt; mpiexec -n {k} {name}.exe\n{E(con)}</code></pre>
<details><summary>Бағдарлама коды · module{mod}/{name}.cpp</summary>
<div class="codewrap"><button class="copy" type="button">Көшіру</button><pre class="src"><code>{hl(src.rstrip())}</code></pre></div></details>
</article>'''


def module_html(m):
    num, title, lead, groups, tests = m
    total = sum(len(g[1]) for g in groups)
    gh = []
    for gname, nums in groups:
        gh.append(f'<h3>{E(gname)} <small>{", ".join(str(n) for n in nums)}</small></h3>')
        gh.append('<div class="tasks">' + "".join(task_html(num, n) for n in nums) + "</div>")
    rows = "".join(f"<tr><td>{i}</td><td>{E(q)}</td><td>{E(a)}</td></tr>" for i, (q, a) in enumerate(tests, 1))
    return f'''<section class="band mod" id="m{num}">
<div class="modhead"><div class="no">{num}</div><div><h2>{E(title)}</h2><p>{E(lead)} {total} тапсырма.</p></div></div>
{"".join(gh)}
<details class="test"><summary>Аралық бақылау тестінің жауаптары</summary>
<div class="scroll"><table class="stack"><thead><tr><th>№</th><th>Сұрақ</th><th>Жауап</th></tr></thead><tbody>{rows}</tbody></table></div></details>
</section>'''


def soj_html():
    T = {1: 0.7655, 2: 0.4175, 4: 0.2279, 8: 0.1489}
    rows, bars = [], []
    for p, t in T.items():
        s = T[1] / t; e = s / p * 100
        rows.append(f"<tr><td>{p}</td><td>{t:.4f}</td><td>{s:.2f}</td><td>{e:.1f}</td></tr>")
        bars.append(f'<div class="bar"><span class="bl">p = {p}</span><span class="track"><span class="ideal" style="width:{p/8*100:.1f}%"></span>'
                    f'<span class="real" style="width:{s/8*100:.1f}%"></span></span><span class="bv">S = {s:.2f}</span></div>')
    sum_src = open(os.path.join(SOJ, "mpi_sum.c"), encoding="utf-8").read()
    cols_src = open(os.path.join(SOJ, "mpi_cols.c"), encoding="utf-8").read()
    run = open(os.path.join(SOJ, "run_output.txt"), encoding="utf-8").read().strip()
    qa = [
        ("MPI технологиясы дегеніміз не?", "Таратылған жадты жүйелерде процестер арасында хабарлама алмасуға арналған стандартты кітапхана интерфейсі (C/C++, Fortran). Әр процестің өз жады бар, деректер тек хабарлама арқылы беріледі."),
        ("MPI_Init() қызметі?", "MPI ортасын инициализациялайды; кез келген басқа MPI функциясынан бұрын шақырылады."),
        ("MPI_Send() мен MPI_Recv() айырмашылығы?", "Send — деректерді dest процесіне жібереді (6 параметр), Recv — source процесінен қабылдайды және хабарлама келгенше күтеді (7 параметр, status қосымша)."),
        ("MPI_Comm_rank() не үшін?", "Процестің коммуникатордағы реттік нөмірін (рангін) анықтайды — сол арқылы процестер әртүрлі жұмыс атқарады."),
        ("MPI_Reduce() міндеті?", "Барлық процестердің мәндерін бір операциямен (SUM, MAX, …) біріктіріп, нәтижені root процесіне береді. Бұл жұмыста жергілікті қосындылар осылай жиналады."),
        ("MPI мен OpenMP айырмашылығы?", "MPI — бөлек жадты процестер, хабарлама алмасу, кластерлерде жұмыс істейді. OpenMP — бір компьютердің ортақ жадындағы ағындар (threads), директивалар арқылы."),
        ("Масштабталу дегеніміз не?", "Процестер саны артқанда бағдарламаның жылдамдауы. Күшті масштабталу — есеп өлшемі тұрақты, әлсіз — әр процеске келетін жұмыс тұрақты."),
        ("Жылдамдыққа қандай факторлар әсер етеді?", "Байланыс уақыты (хабарламалар саны мен өлшемі), жүктеменің тең бөлінбеуі, тізбекті бөліктер (Амдал заңы), синхрондау, физикалық ядролар саны."),
        ("Процестер саны уақытқа қалай әсер етеді?", "Есептеу бөлігі p есе қысқарады, бірақ байланыс пен синхрондау шығыны өседі; сондықтан S(p) p-дан баяу өседі: S(8) = 5,14."),
        ("Тиімділікті қалай арттыруға болады?", "Әр процестің жұмысын көбейту (үлкен N), хабарламалар санын азайту, коллективтік операцияларды (Scatter, Reduce) қолдану, жүктемені тең бөлу, ядролардан артық процесс іске қоспау."),
    ]
    qa_h = "".join(f"<div class='qa'><h4>{i}. {E(q)}</h4><p>{E(a)}</p></div>" for i, (q, a) in enumerate(qa, 1))
    return f'''<section class="band soj" id="soj2">
<div class="modhead"><div class="no">С</div><div><h2>СӨЖ-2. Массив қосындысын параллель есептеу</h2>
<p>«MPI функцияларын пайдалана отырып параллельді бағдарламалау». 1000 бүтін саннан тұратын массив процестерге бөлінеді, әр процесс жергілікті қосындыны табады, MPI_Reduce оларды біріктіреді. Жоба: Desktop\\SOJ2_MPI (C + MS-MPI).</p></div></div>
<div class="sojgrid">
<div><h3>Өнімділік: S(8) = 5,14, тиімділік 64%</h3>
<p class="note">N = 1000, есептеу 2·10⁶ рет қайталанды (REPEAT), уақыт MPI_Wtime арқылы. Сұр жолақ — идеал S = p.</p>
<div class="bars">{"".join(bars)}</div>
<div class="scroll"><table><thead><tr><th>Процестер, p</th><th>Уақыт T(p), с</th><th>Жылдамдату S = T(1)/T(p)</th><th>Тиімділік E = S/p, %</th></tr></thead><tbody>{"".join(rows)}</tbody></table></div>
<p>Тиімділіктің төмендеу себебі: процестер көбейген сайын әр процестің есептеу үлесі азаяды, ал MPI_Send/MPI_Recv, MPI_Reduce және MPI_Barrier шығыны тұрақты қалады немесе өседі; 8 процесс кезінде физикалық ядролардан тыс логикалық ағындар да қолданылады.</p></div>
<div><h3>Алгоритм</h3><ol class="steps">
<li><b>MPI_Init</b>, <b>MPI_Comm_size</b>, <b>MPI_Comm_rank</b> — орта, процестер саны, ранг.</li>
<li><b>MPI_Bcast</b> — N және REPEAT барлық процестерге таратылады.</li>
<li>0-процесс 1…N массивін құрып, бөліктерін <b>MPI_Send</b> арқылы жібереді; қалғандары <b>MPI_Recv</b> арқылы алады (қалдық алғашқы процестерге бір-бірден).</li>
<li>Әр процесс жергілікті қосындыны есептейді.</li>
<li><b>MPI_Reduce</b> (MPI_SUM) — жалпы қосынды 0-процеске; уақыттар MPI_MAX арқылы.</li>
<li>Тексеру: N(N+1)/2 = 500500. <b>MPI_Finalize</b>.</li></ol>
<p>Қосымша: <b>mpi_cols.c</b> — 50×20 матрицаны бағандар бойынша бөлу (MPI_Type_vector + Send/Recv).</p></div>
</div>
<pre class="out"><code>{E(run)}</code></pre>
<details><summary>Бағдарлама коды · mpi_sum.c</summary><div class="codewrap"><button class="copy" type="button">Көшіру</button><pre class="src"><code>{hl(sum_src.rstrip())}</code></pre></div></details>
<details><summary>Бағдарлама коды · mpi_cols.c (бағандар бойынша бөлу)</summary><div class="codewrap"><button class="copy" type="button">Көшіру</button><pre class="src"><code>{hl(cols_src.rstrip())}</code></pre></div></details>
<details class="test"><summary>Бақылау сұрақтарының жауаптары</summary><div class="qagrid">{qa_h}</div></details>
</section>'''


def samples():
    import json
    res = {}
    for m in MODULES:
        for _, nums in m[3]:
            for n in nums:
                name = f"MPIBegin{n}"
                outs = sorted(glob.glob(os.path.join(HERE, "outputs", name + "_K*.txt")))
                pick = [o for o in outs if PREFER.get(name, "") and o.endswith(PREFER[name] + ".txt")] or outs
                o = pick[0]
                k = int(re.search(r"_K(\d+)", o).group(1))
                rows = [[] for _ in range(k)]
                lines = open(o, encoding="utf-8").read().splitlines()
                for i, ln in enumerate(lines):
                    mm = re.match(r"\s*Процесс (\d+) \| .*: (\S+)\s*$", ln)
                    if mm and not (i + 1 < len(lines) and lines[i + 1].startswith("    !")):
                        rows[int(mm.group(1))].append(mm.group(2))
                res[n] = {"k": k, "mod": m[0], "rows": [" ".join(r) for r in rows]}
    return json.dumps(res, ensure_ascii=False)


def main():
    tpl = open(os.path.join(HERE, "site_template.html"), encoding="utf-8").read()
    nav = "".join(f'<a href="#m{m[0]}"><b>{m[0]}</b> {E(m[1])}<small>{sum(len(g[1]) for g in m[3])} тапсырма</small></a>' for m in MODULES)
    body = soj_html() + "".join(module_html(m) for m in MODULES)
    opts = "".join(f'<optgroup label="Модуль {m[0]}">' + "".join(f'<option value="{n}">MPIBegin{n}</option>' for _, ns in m[3] for n in ns) + "</optgroup>" for m in MODULES)
    out = tpl.replace("{{NAV}}", nav).replace("{{BODY}}", body).replace("{{OPTS}}", opts).replace("{{SAMPLES}}", samples())
    os.makedirs(os.path.join(HERE, "docs"), exist_ok=True)
    p = os.path.join(HERE, "docs", "index.html")
    open(p, "w", encoding="utf-8").write(out)
    print("Saved:", p, len(out.encode("utf-8")), "bytes")


main()
