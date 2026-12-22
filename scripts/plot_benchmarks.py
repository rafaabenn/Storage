"""
Genere les graphiques et le tableau recapitulatif des benchmarks (livrable L04).

Lit results/benchmarks.txt (toutes les executions qu'il contient),
fait la moyenne des executions et ecrit :
  - results/graphs/strategies_log.svg   : B01-B05, temps selon la taille (log-log)
  - results/graphs/strategies_100k.svg  : B01-B05 a 100 000 capteurs
  - results/graphs/decorator_100k.svg   : B06, surcout du Decorator a 100 000 capteurs
  - results/benchmarks_summary.md       : tableaux de toutes les moyennes

Aucune dependance externe : Python 3 standard uniquement.
Usage (depuis la racine du projet) : python scripts/plot_benchmarks.py
"""

import math
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INPUT = ROOT / "results" / "benchmarks.txt"
GRAPHS = ROOT / "results" / "graphs"
SUMMARY = ROOT / "results" / "benchmarks_summary.md"

STORAGES = ["MapStorage", "HashStorage"]
OPERATIONS = ["Insertion", "Recherche", "Suppression", "Parcours", "Recherche range"]
OP_LABELS = {
    "Insertion": "B01 Insertion",
    "Recherche": "B02 Recherche exacte",
    "Suppression": "B03 Suppression",
    "Parcours": "B04 Parcours complet",
    "Recherche range": "B05 Recherche par intervalle",
}
DECO_OPS = ["INSERTION", "RECHERCHE", "MODIFICATION", "SUPPRESSION"]

# Palette (categorielle, ordre fixe) et encres
COLORS = {"MapStorage": "#257de0", "HashStorage": "#f47230"}
SURFACE = "#ffffff"
TEXT = "#191919"
TEXT_2 = "#666666"
GRID = "#e6e6e6"
AXIS = "#bdbdbd"
FONT = "font-family='Segoe UI, Helvetica, Arial, sans-serif'"


# ---------------------------------------------------------------- parsing

def parse(text):
    """Renvoie (nb_executions, strategies, decorator).
    strategies[(storage, n, op)] -> liste de temps (ms)
    decorator[(storage, n, op)]  -> liste de (sans, avec)"""
    runs = text.split("BENCHMARK DU MOTEUR DE STOCKAGE")[1:]
    strategies = defaultdict(list)
    decorator = defaultdict(list)

    for run in runs:
        storage, n, deco_mode, deco_op, without = None, None, False, None, None
        for raw in run.splitlines():
            line = raw.strip()
            if m := re.match(r"Stockage : (\w+)", line):
                storage, deco_mode = m.group(1), False
            elif m := re.match(r"DECORATOR : (\w+)", line):
                storage, deco_mode = m.group(1), True
            elif m := re.match(r"Nombre de capteurs : (\d+)", line):
                n = int(m.group(1))
            elif not deco_mode and (m := re.match(r"(.+?)\s*: ([\d.]+) ms", line)):
                op = m.group(1).strip()
                if op in OPERATIONS:
                    strategies[(storage, n, op)].append(float(m.group(2)))
            elif deco_mode and line in DECO_OPS:
                deco_op = line
            elif deco_mode and (m := re.match(r"Sans Decorator : ([\d.]+)", line)):
                without = float(m.group(1))
            elif deco_mode and (m := re.match(r"Avec Decorator : ([\d.]+)", line)):
                decorator[(storage, n, deco_op)].append((without, float(m.group(1))))

    return len(runs), strategies, decorator


def mean(values):
    return sum(values) / len(values)


# ---------------------------------------------------------------- svg helpers

def svg_open(width, height):
    return [f"<svg xmlns='http://www.w3.org/2000/svg' width='{width}' height='{height}' "
            f"viewBox='0 0 {width} {height}' {FONT}>",
            f"<rect width='{width}' height='{height}' fill='{SURFACE}'/>"]


def text(x, y, s, size=12, color=TEXT, anchor="start", weight="normal"):
    return (f"<text x='{x:.1f}' y='{y:.1f}' font-size='{size}' fill='{color}' "
            f"text-anchor='{anchor}' font-weight='{weight}'>{s}</text>")


def legend(x, y):
    out = []
    for i, storage in enumerate(STORAGES):
        lx = x + i * 150
        out.append(f"<rect x='{lx}' y='{y - 10}' width='12' height='12' rx='3' "
                   f"fill='{COLORS[storage]}'/>")
        out.append(text(lx + 18, y, storage, 12, TEXT))
    return out


def fmt_ms(v):
    if v >= 100:
        return f"{v:.0f}"
    if v >= 10:
        return f"{v:.1f}"
    if v >= 1:
        return f"{v:.2f}"
    return f"{v:.3f}"


# ---------------------------------------------------------------- chart 1

def chart_log(strategies, sizes, runs):
    """Petits multiples log-log : un panneau par operation, axe Y commun."""
    panel_w, panel_h = 230, 210
    left, top, gap = 60, 92, 24
    width = left + 5 * panel_w + 4 * gap + 20
    height = top + panel_h + 70

    all_vals = [mean(v) for v in strategies.values()]
    y_min = 10 ** math.floor(math.log10(min(all_vals)))
    y_max = 10 ** math.ceil(math.log10(max(all_vals)))
    x_min, x_max = math.log10(sizes[0]), math.log10(sizes[-1])

    out = svg_open(width, height)
    out.append(text(20, 30, "Temps moyen selon le nombre de capteurs (B01 a B05)", 17, TEXT, weight="600"))
    out.append(text(20, 52, f"Echelles logarithmiques, moyenne de {runs} execution(s) x 5 repetitions, en ms",
                    12, TEXT_2))
    out += legend(20, 76)

    for p, op in enumerate(OPERATIONS):
        x0 = left + p * (panel_w + gap)
        plot_l, plot_r = x0 + 8, x0 + panel_w - 50
        plot_t, plot_b = top + 26, top + panel_h

        def px(n):
            return plot_l + (math.log10(n) - x_min) / (x_max - x_min) * (plot_r - plot_l)

        def py(v):
            frac = (math.log10(v) - math.log10(y_min)) / (math.log10(y_max) - math.log10(y_min))
            return plot_b - frac * (plot_b - plot_t)

        out.append(text(x0 + 8, top + 8, OP_LABELS[op], 13, TEXT, weight="600"))

        # grille horizontale (decades)
        d = y_min
        while d <= y_max * 1.0001:
            y = py(d)
            out.append(f"<line x1='{plot_l}' x2='{plot_r}' y1='{y:.1f}' y2='{y:.1f}' "
                       f"stroke='{GRID}' stroke-width='1'/>")
            if p == 0:
                label = f"{d:g}"
                out.append(text(plot_l - 8, y + 4, label, 11, TEXT_2, "end"))
            d *= 10

        # axe X
        out.append(f"<line x1='{plot_l}' x2='{plot_r}' y1='{plot_b}' y2='{plot_b}' "
                   f"stroke='{AXIS}' stroke-width='1'/>")
        for n in sizes:
            out.append(text(px(n), plot_b + 18, f"{n // 1000}k", 11, TEXT_2, "middle"))

        # series
        ends = []
        for storage in STORAGES:
            pts = [(px(n), py(mean(strategies[(storage, n, op)]))) for n in sizes]
            path = " ".join(f"{x:.1f},{y:.1f}" for x, y in pts)
            out.append(f"<polyline points='{path}' fill='none' stroke='{COLORS[storage]}' "
                       f"stroke-width='2' stroke-linejoin='round' stroke-linecap='round'/>")
            for x, y in pts:
                out.append(f"<circle cx='{x:.1f}' cy='{y:.1f}' r='4' fill='{COLORS[storage]}' "
                           f"stroke='{SURFACE}' stroke-width='2'/>")
            ends.append([pts[-1][1], storage, mean(strategies[(storage, sizes[-1], op)])])

        # libelles de fin (valeur a 100k), ecartes s'ils se chevauchent
        ends.sort()
        if len(ends) == 2 and ends[1][0] - ends[0][0] < 14:
            mid = (ends[0][0] + ends[1][0]) / 2
            ends[0][0], ends[1][0] = mid - 7, mid + 7
        for y, storage, v in ends:
            out.append(text(plot_r + 8, y + 4, fmt_ms(v), 11, TEXT))

    out.append(text(left + 8, height - 18,
                    "Nombre de capteurs. Valeurs affichees a droite : temps a 100 000 capteurs (ms).",
                    11, TEXT_2))
    out.append("</svg>")
    return "\n".join(out)


# ---------------------------------------------------------------- bar charts

def chart_bars(title, subtitle, categories, values, unit, note):
    """Barres horizontales groupees : values[storage][i]."""
    label_w, bar_h, inner_gap, group_gap = 210, 18, 2, 22
    top, plot_w = 100, 520
    width = label_w + plot_w + 110
    group_h = 2 * bar_h + inner_gap
    height = top + len(categories) * (group_h + group_gap) + 40

    vmax = max(v for s in STORAGES for v in values[s])
    out = svg_open(width, height)
    out.append(text(20, 30, title, 17, TEXT, weight="600"))
    out.append(text(20, 52, subtitle, 12, TEXT_2))
    out += legend(20, 78)

    x0 = label_w
    out.append(f"<line x1='{x0}' x2='{x0}' y1='{top - 6}' "
               f"y2='{height - 40}' stroke='{AXIS}' stroke-width='1'/>")

    for i, cat in enumerate(categories):
        gy = top + i * (group_h + group_gap)
        out.append(text(x0 - 12, gy + group_h / 2 + 4, cat, 12, TEXT, "end"))
        for j, storage in enumerate(STORAGES):
            v = values[storage][i]
            w = max(2.0, v / vmax * plot_w)
            y = gy + j * (bar_h + inner_gap)
            # extremite arrondie cote donnees, ancree sur l'axe
            r = min(4, w / 2)
            out.append(
                f"<path d='M{x0},{y} h{w - r:.1f} a{r},{r} 0 0 1 {r},{r} v{bar_h - 2 * r} "
                f"a{r},{r} 0 0 1 {-r},{r} h{-(w - r):.1f} z' fill='{COLORS[storage]}'/>")
            out.append(text(x0 + w + 6, y + bar_h - 5, f"{fmt_ms(v)} {unit}", 11, TEXT))

    out.append(text(20, height - 14, note, 11, TEXT_2))
    out.append("</svg>")
    return "\n".join(out)


# ---------------------------------------------------------------- summary

def summary_md(strategies, decorator, sizes, runs):
    lines = ["# Resultats des benchmarks (moyennes)", "",
             f"Genere par `scripts/plot_benchmarks.py` a partir de `results/benchmarks.txt` : "
             f"moyenne de **{runs} execution(s)**, chacune etant elle-meme la moyenne de 5 repetitions. "
             "Temps en millisecondes.", ""]

    for n in sizes:
        lines += [f"## {n:,} capteurs".replace(",", " "), "",
                  "| Operation | MapStorage (ms) | HashStorage (ms) | Rapport Map / Hash |",
                  "|---|---:|---:|---:|"]
        for op in OPERATIONS:
            m = mean(strategies[("MapStorage", n, op)])
            h = mean(strategies[("HashStorage", n, op)])
            lines.append(f"| {OP_LABELS[op]} | {m:.4f} | {h:.4f} | {m / h:.2f} |")
        lines.append("")

    lines += ["## Croissance entre 1 000 et 100 000 capteurs (x100 elements)", "",
              "Facteur = temps(100k) / temps(1k). Attendu pour O(n) : environ 100 ; "
              "pour O(n log n) : environ 167 ; un facteur superieur traduit aussi les effets de cache.", "",
              "| Operation | MapStorage | HashStorage |", "|---|---:|---:|"]
    for op in OPERATIONS:
        row = []
        for s in STORAGES:
            row.append(mean(strategies[(s, sizes[-1], op)]) / mean(strategies[(s, sizes[0], op)]))
        lines.append(f"| {OP_LABELS[op]} | x{row[0]:.0f} | x{row[1]:.0f} |")
    lines.append("")

    lines += ["## B06 : cout du Decorator", "",
              "| Taille | Operation | Stockage | Sans (ms) | Avec (ms) | Surcout |",
              "|---:|---|---|---:|---:|---:|"]
    for n in sizes:
        for op in DECO_OPS:
            for s in STORAGES:
                pairs = decorator[(s, n, op)]
                wo = mean([a for a, _ in pairs])
                wi = mean([b for _, b in pairs])
                lines.append(f"| {n} | {op.capitalize()} | {s} | {wo:.4f} | {wi:.4f} | "
                             f"{(wi - wo) / wo * 100:+.1f} % |")
    lines.append("")
    return "\n".join(lines)


# ---------------------------------------------------------------- main

def main():
    if not INPUT.exists():
        sys.exit(f"Fichier introuvable : {INPUT}. Lancez d'abord le benchmark (option 12).")

    content = INPUT.read_text(encoding="utf-8", errors="replace")
    if not content.strip():
        sys.exit(f"{INPUT} est vide : lancez le benchmark (option 12 du menu) "
                 "depuis la racine du projet, puis relancez ce script.")

    runs, strategies, decorator = parse(content)
    if runs == 0 or not strategies:
        sys.exit("Aucun resultat de benchmark trouve dans le fichier "
                 "(format inattendu ou execution interrompue).")

    sizes = sorted({n for (_, n, _) in strategies})
    big = sizes[-1]
    GRAPHS.mkdir(parents=True, exist_ok=True)

    (GRAPHS / "strategies_log.svg").write_text(chart_log(strategies, sizes, runs), encoding="utf-8")

    values = {s: [mean(strategies[(s, big, op)]) for op in OPERATIONS] for s in STORAGES}
    (GRAPHS / "strategies_100k.svg").write_text(chart_bars(
        f"Temps moyen a {big:,} capteurs".replace(",", " "),
        f"Moyenne de {runs} execution(s) x 5 repetitions",
        [OP_LABELS[op] for op in OPERATIONS], values, "ms",
        "Plus court = plus rapide."), encoding="utf-8")

    overhead = {}
    for s in STORAGES:
        overhead[s] = []
        for op in DECO_OPS:
            pairs = decorator[(s, big, op)]
            wo = mean([a for a, _ in pairs])
            wi = mean([b for _, b in pairs])
            overhead[s].append((wi - wo) / wo * 100)
    (GRAPHS / "decorator_100k.svg").write_text(chart_bars(
        f"B06 : surcout du Decorator a {big:,} capteurs".replace(",", " "),
        f"(temps avec - temps sans) / temps sans, moyenne de {runs} execution(s)",
        [op.capitalize() for op in DECO_OPS], overhead, "%",
        "Surcout = lecture de l'horloge + compteurs + appel virtuel supplementaire."),
        encoding="utf-8")

    SUMMARY.write_text(summary_md(strategies, decorator, sizes, runs), encoding="utf-8")

    print(f"{runs} execution(s) lue(s).")
    for f in ["strategies_log.svg", "strategies_100k.svg", "decorator_100k.svg"]:
        print(f"  -> results/graphs/{f}")
    print("  -> results/benchmarks_summary.md")


if __name__ == "__main__":
    main()
