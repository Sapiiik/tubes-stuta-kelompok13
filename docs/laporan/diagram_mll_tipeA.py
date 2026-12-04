# diagram_mll_tipeA.py
# Sumber gambar diagram_mll_tipeA.png (Model MLL Tipe A, Kelompok 13).
# Gaya mengikuti contoh Tipe A di halaman 2 PDF pengumuman tubes:
# List Parent (Team) di atas, list relasi turun dari tiap team, List Child (Karakter) di bawah.
# Jalankan: python diagram_mll_tipeA.py  (butuh matplotlib)

import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "diagram_mll_tipeA.png")

# Warna mengikuti contoh PDF
C_PARENT = "#5B9BD5"   # info team
C_PNEXT = "#9DC3E6"    # pointer next team
C_REL = "#C5E0B4"      # firstRelasi / next relasi
C_RCHILD = "#F8CBAD"   # pointer child pada relasi
C_CHILD = "#C55A11"    # info karakter
C_CNEXT = "#F8CBAD"    # pointer next karakter
BLUE = "#2E75B6"
GREEN = "#38761D"
BROWN = "#843C0C"
RED = "#C00000"

fig, ax = plt.subplots(figsize=(18, 10.5))
ax.set_xlim(0, 18)
ax.set_ylim(-0.6, 10.2)
ax.axis("off")


def box(x, y, w, h, color, text="", tc="black", fs=9, bold=False, ls="-"):
    ax.add_patch(Rectangle((x, y), w, h, facecolor=color, edgecolor="#404040", lw=1.2, linestyle=ls))
    if text:
        ax.text(x + w / 2, y + h / 2, text, ha="center", va="center", fontsize=fs, color=tc,
                fontweight="bold" if bold else "normal")


def nil(x, y, w, h):
    ax.plot([x + 0.08, x + w - 0.08], [y + 0.08, y + h - 0.08], color="black", lw=1.3)


def arrow(pts, color, lw=1.6):
    xs = [p[0] for p in pts]
    ys = [p[1] for p in pts]
    ax.plot(xs[:-1] + [xs[-1]], ys[:-1] + [ys[-1]], color=color, lw=lw, solid_capstyle="round")
    ax.annotate("", xy=pts[-1], xytext=pts[-2],
                arrowprops=dict(arrowstyle="-|>", color=color, lw=lw, mutation_scale=16))


# ---------------- List Parent ----------------
PY, PH = 8.6, 0.9
ax.text(1.2, 9.85, "List Parent (List Team)", fontsize=12, fontweight="bold", color=BLUE)
box(0.2, 9.2, 0.45, 0.45, C_PNEXT)
ax.text(0.42, 9.75, "first", ha="center", fontsize=9, style="italic")

teams = [("T01", "National", 1.2), ("T02", "Hyperbloom", 7.4)]
INFO_W, CELL = 2.4, 0.45
fr_x = {}
for tid, nama, x in teams:
    box(x, PY, INFO_W, PH, C_PARENT, f"{tid}\n{nama}", tc="white", fs=10, bold=True)
    box(x + INFO_W, PY, CELL, PH, C_REL)
    box(x + INFO_W + CELL, PY, CELL, PH, C_PNEXT)
    fr_x[tid] = x + INFO_W
arrow([(0.42, 9.2), (0.42, PY + PH / 2), (1.2, PY + PH / 2)], BLUE)
# next T01 -> T02
arrow([(1.2 + INFO_W + 1.5 * CELL, PY + PH / 2), (7.4, PY + PH / 2)], BLUE)
# T03..T05 (diringkas)
GX = 13.4
box(GX, PY, 3.1, PH, "#DEEBF7", "T03 Freeze Ayaka -> T04 Hu Tao\nDouble Hydro -> T05 Mono Geo", fs=8.5, ls="--")
box(GX + 3.1, PY, CELL, PH, C_PNEXT)
nil(GX + 3.1, PY, CELL, PH)
ax.text(GX + 3.1 + CELL / 2, PY - 0.25, "nullptr", ha="center", fontsize=8.5, style="italic")
arrow([(7.4 + INFO_W + 1.5 * CELL, PY + PH / 2), (GX, PY + PH / 2)], BLUE)
ax.text(GX + 1.55, PY + PH + 0.12, "(relasi T03-T05 tidak digambar, lihat Tabel Data Team)",
        ha="center", fontsize=8, style="italic", color="#555555")
ax.text(fr_x["T01"] + CELL / 2, PY + PH + 0.12, "firstRelasi", ha="center", fontsize=8, style="italic")
ax.text(fr_x["T01"] + 1.5 * CELL, PY - 0.25, "next", ha="center", fontsize=8, style="italic")

# ---------------- List Relasi ----------------
rel = {"T01": ["C01", "C02", "C03", "C04"], "T02": ["C05", "C06", "C03", "C07"]}
RH, RGAP = 0.5, 1.0
rel_y0 = 7.45
rel_nodes = []  # (tid, idx, cid, x_childcell_right, y_mid)
for tid in ["T01", "T02"]:
    x = fr_x[tid]
    ax.text(x - 0.15, rel_y0 + RH / 2, "List Relasi " + tid, ha="right", va="center", fontsize=9.5,
            fontweight="bold", color=GREEN)
    # firstRelasi -> relasi pertama
    arrow([(x + CELL / 2, PY + PH / 2), (x + CELL / 2, rel_y0 + RH)], GREEN)
    for i, cid in enumerate(rel[tid]):
        y = rel_y0 - i * RGAP
        box(x, y, CELL, RH, C_REL)
        box(x + CELL, y, CELL, RH, C_RCHILD)
        if i < len(rel[tid]) - 1:
            arrow([(x + CELL / 2, y + RH / 2), (x + CELL / 2, y - RGAP + RH)], GREEN)
        else:
            nil(x, y, CELL, RH)
            ax.text(x + CELL / 2, y - 0.25, "nullptr", ha="center", fontsize=8.5, style="italic")
        rel_nodes.append((tid, i, cid, x + 2 * CELL, y + RH / 2))
    ax.text(x + 1.5 * CELL, rel_y0 + RH + 0.08, "child", ha="center", fontsize=8, style="italic")

# ---------------- List Child ----------------
CY, CH = 0.9, 0.9
CI_W = 1.5
chars = [("C01", "Xiangling"), ("C02", "Bennett"), ("C03", "Xingqiu"), ("C04", "Chongyun"),
         ("C05", "Nahida"), ("C06", "Raiden Shogun"), ("C07", "Yelan")]
cx = {}
ax.text(1.0, 0.25, "List Child (List Karakter)", fontsize=12, fontweight="bold", color=BROWN)
box(0.2, 2.35, 0.45, 0.45, C_CNEXT)
ax.text(0.42, 2.9, "first", ha="center", fontsize=9, style="italic")
for i, (cid, nama) in enumerate(chars):
    x = 0.95 + i * 2.08
    face = C_CHILD
    box(x, CY, CI_W, CH, face, f"{cid}\n{nama}", tc="white", fs=9 if len(nama) > 10 else 9.5, bold=True)
    box(x + CI_W, CY, CELL, CH, C_CNEXT)
    cx[cid] = x + CI_W / 2
    arrow([(x + CI_W + CELL / 2, CY + CH / 2), (x + 2.08, CY + CH / 2)], BROWN)
arrow([(0.42, 2.35), (0.42, CY + CH / 2), (0.95, CY + CH / 2)], BROWN)
LX = 0.95 + 7 * 2.08
box(LX, CY, 1.75, CH, "#F4B183", "C08 ... C18\n(11 karakter lain)", fs=8.5, ls="--")
box(LX + 1.75, CY, CELL, CH, C_CNEXT)
nil(LX + 1.75, CY, CELL, CH)
ax.text(LX + 1.75 + CELL / 2, CY - 0.25, "nullptr", ha="center", fontsize=8.5, style="italic")

# Sorot Xingqiu (C03) sebagai bukti M-to-N
x3 = cx["C03"] - CI_W / 2
ax.add_patch(Rectangle((x3 - 0.06, CY - 0.06), CI_W + CELL + 0.12, CH + 0.12, fill=False, edgecolor=RED, lw=2.4))

# ---------------- Pointer child (relasi -> karakter) ----------------
# Rute ortogonal: kanan ke lajur vertikal unik -> turun ke kanal horizontal unik -> ke atas target.
lane_x = {"T01": [4.62, 4.80, 4.98, 5.16], "T02": [10.82, 11.00, 11.18, 11.36]}
chan_y = {("T01", 0): 3.85, ("T01", 1): 3.65, ("T01", 2): 3.45, ("T01", 3): 3.25,
          ("T02", 0): 3.05, ("T02", 1): 2.85, ("T02", 2): 2.65, ("T02", 3): 2.45}
target_off = {("T01", "C03"): -0.25, ("T02", "C03"): 0.25}
for tid, i, cid, sx, sy in rel_nodes:
    lx = lane_x[tid][i]
    hy = chan_y[(tid, i)]
    tx = cx[cid] + target_off.get((tid, cid), 0.0)
    color = RED if cid == "C03" else BROWN
    lw = 2.2 if cid == "C03" else 1.5
    arrow([(sx - CELL / 2, sy), (lx, sy), (lx, hy), (tx, hy), (tx, CY + CH)], color, lw)

ax.annotate("C03 Xingqiu ditunjuk oleh relasi milik T01 dan T02\n(hubungan M ke N; data karakter tidak disalin)",
            xy=(cx["C03"] + 0.1, CY + CH + 0.05), xytext=(5.6, 6.0), fontsize=9.5, color=RED,
            ha="left", arrowprops=dict(arrowstyle="-", color=RED, lw=1, linestyle=":"))

# ---------------- Legenda ----------------
LGX, LGY = 13.0, 6.9
ax.add_patch(Rectangle((LGX - 0.2, LGY - 2.55), 4.85, 3.05, facecolor="white", edgecolor="#808080", lw=1))
ax.text(LGX, LGY + 0.2, "Keterangan", fontsize=10, fontweight="bold")
items = [
    (C_PARENT, "info Team (idTeam, namaTeam, ...)"),
    (C_REL, "firstRelasi (Team) / next (Relasi)"),
    (C_PNEXT, "next (Team)"),
    (C_RCHILD, "child (Relasi) / next (Karakter)"),
    (C_CHILD, "info Karakter (idKarakter, nama, ...)"),
]
for k, (c, t) in enumerate(items):
    yy = LGY - 0.35 - k * 0.38
    box(LGX, yy, 0.4, 0.28, c)
    ax.text(LGX + 0.55, yy + 0.14, t, va="center", fontsize=8.5)
yy = LGY - 0.35 - 5 * 0.38
box(LGX, yy, 0.4, 0.28, "white")
nil(LGX, yy, 0.4, 0.28)
ax.text(LGX + 0.55, yy + 0.14, "nullptr (akhir list)", va="center", fontsize=8.5)

ax.set_title("Model Multi Linked List Tipe A - Komposisi Tim dan Karakter Genshin Impact (Kelompok 13)",
             fontsize=13, fontweight="bold", pad=6)
plt.savefig(OUT, dpi=220, bbox_inches="tight", facecolor="white")
print("saved", OUT)
