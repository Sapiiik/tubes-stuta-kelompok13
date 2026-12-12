# build_laporan_p2.py
# Membuat Laporan_Progress2_Kelompok13.docx dari laporan sebelumnya (format sama, isi diperbarui).
# Jalankan: python build_laporan_p2.py <docx_sumber>
import copy, io, os, sys
import docx
from PIL import Image, ImageDraw
from docx.shared import Cm, Pt
from docx.oxml.ns import qn

HERE = os.path.dirname(os.path.abspath(__file__))
d = docx.Document(sys.argv[1])
P = list(d.paragraphs)   # indeks mengacu ke dokumen sumber, tidak bergeser saat ada sisipan

def cari(awal):
    hasil = [p for p in P if p.text.startswith(awal)]
    assert len(hasil) == 1, (awal, len(hasil))
    return hasil[0]

def isi(p, bagian):
    """Ganti teks p dengan [(teks, bold)], format run pertama dipertahankan."""
    contoh = copy.deepcopy(p.runs[0]._r)
    for r in list(p.runs):
        r._r.getparent().remove(r._r)
    for teks, bold in bagian:
        p._p.append(copy.deepcopy(contoh))
        r = p.runs[-1]
        r.text = teks
        r.bold = bold
    return p

def salin(contoh, acuan, bagian):
    """Sisipkan salinan paragraf contoh SEBELUM acuan."""
    if isinstance(bagian, str):
        bagian = [(bagian, contoh.runs[0].bold)]
    baru = copy.deepcopy(contoh._p)
    acuan._p.addprevious(baru)
    return isi(docx.text.paragraph.Paragraph(baru, contoh._parent), bagian)

def ganti(p, lama, baru):
    for r in p.runs:
        if lama in r.text:
            r.text = r.text.replace(lama, baru)
            return
    raise AssertionError((lama, p.text))

judul = P[0]

# ---------- sampul ----------
def sampul(teks, bold=False, ukuran=12, sebelum=0, sesudah=6):
    q = salin(judul, judul, [(teks, bold)])
    q.paragraph_format.space_before, q.paragraph_format.space_after = Pt(sebelum), Pt(sesudah)
    q.runs[0].underline = False
    q.runs[0].font.size = Pt(ukuran)
sampul("LAPORAN PROGRESS 2 (80%)", True, 16, sebelum=70)
sampul("TUGAS BESAR STRUKTUR DATA", True, 14, sesudah=40)
sampul("Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact", True, 14)
sampul("Multi Linked List Tipe A", sesudah=50)
sampul("Kelompok 13", True)
sampul("Abdullah Syafiq (103062500186)")
sampul("Andhika Setyo Pratikno (103062500183)", sesudah=40)
sampul("Mata Kuliah : Struktur Data")
sampul("Kelas : S1IT-KJ-25-04")
sampul("Asisten Praktikum : Wulang Dhanadipa", sesudah=70)
sampul("PROGRAM STUDI S1 TEKNOLOGI INFORMASI", True)
sampul("TAHUN AKADEMIK 2026/2027 SEMESTER GANJIL", True)
sampul("13 Desember 2026")
judul.paragraph_format.page_break_before = True
# Sampul tanpa nomor; halaman isi pertama tetap bernomor 1.
sec = d.sections[0]
sec.different_first_page_header_footer = True
pg = sec._sectPr.find(qn('w:pgNumType'))
if pg is None:
    pg = docx.oxml.OxmlElement('w:pgNumType')
    sec._sectPr.find(qn('w:pgMar')).addnext(pg)
pg.set(qn('w:start'), '0')

# ---------- menu: konfirmasi hapus ----------
salin(cari("Setelah salah satu menu"), P[56], [
    ("Sebelum menghapus team atau karakter, program menampilkan jumlah relasi yang ikut terhapus dan "
     "meminta konfirmasi y/n. Penghapusan hanya dijalankan jika pengguna memilih y.", None)])

# ---------- progres ----------
kontribusi = cari("13. Persen Kontribusi")
salin(kontribusi, kontribusi, "13. Progres Pengerjaan")
poin = cari("a.  Kelola Team")
for q in [
    [("a.  ", None), ("Progress 1", True), (" : spesifikasi a, b, c, f, g, h, i, j, k (45 poin), selesai", None)],
    [("b.  ", None), ("Progress 2", True), (" : spesifikasi d, e, l, m, o, q, r (35 poin), selesai", None)],
    [("c.  ", None), ("Target Progress 3", True), (" : spesifikasi n, p, s (20 poin), belum dikerjakan", None)],
]:
    salin(poin, kontribusi, q)
salin(P[3], kontribusi, [
    ("Sampai Progress 2, 16 dari 19 spesifikasi sudah selesai dengan total 80 dari 100 poin (80%). Program "
     "berhasil di-compile tanpa error. Penghapusan sudah kami uji pada posisi awal, tengah, akhir, dan saat "
     "hanya tersisa satu data. Kami juga menghapus C03 Xingqiu yang dipakai di tiga team, lalu memastikan "
     "T01, T02, dan T04 tetap bisa ditampilkan dan tidak lagi memuat karakter tersebut.", None)])
ganti(kontribusi, "13. ", "14. ")

# ---------- lampiran ----------
lamp = cari("Lampiran ini memuat")
isi(lamp, [("Lampiran ini memuat flowchart alur utama program, empat spesifikasi Progress 1 yang memiliki "
            "beberapa pengecekan berurutan, yaitu insert team (a), insert karakter (b), insert relasi (c), dan "
            "delete relasi (f), serta dua spesifikasi Progress 2, yaitu delete team (d) dan delete karakter (e).", None)])

pb, h, par, gbr, cap = P[148], P[149], P[150], P[151], P[152]
akhir = d.element.body.sectPr
def tambah(contoh, bagian=None):
    baru = copy.deepcopy(contoh._p)
    akhir.addprevious(baru)
    q = docx.text.paragraph.Paragraph(baru, contoh._parent)
    if bagian:
        isi(q, [(bagian, contoh.runs[0].bold)])
    return q
def lampiran(judul_, teks, png, tinggi, keterangan):
    tambah(pb)
    tambah(h, judul_)
    tambah(par, teks)
    g = tambah(gbr)
    for r in list(g.runs):
        r._r.getparent().remove(r._r)
    g.add_run().add_picture(os.path.join(HERE, "flowchart", png), height=Cm(tinggi))
    g.runs[0]._r.find('.//' + qn('wp:docPr')).set('descr', keterangan)
    tambah(cap, keterangan)

lampiran("A.6 Flowchart Delete Data Team (Spesifikasi d)",
         "Seluruh node relasi milik team dibebaskan lebih dulu, kemudian node team dilepas dari list parent. "
         "Data karakter tidak ikut terhapus.",
         "A6_deleteTeam.png", 18.0, "Gambar A.6 Flowchart deleteTeam")
lampiran("A.7 Flowchart Delete Data Karakter (Spesifikasi e)",
         "Node karakter tidak menyimpan pointer balik ke team, sehingga semua team harus ditelusuri untuk melepas "
         "relasinya. Setelah tidak ada relasi yang menunjuk karakter tersebut, barulah node karakter dihapus.",
         "A7_deleteKarakter.png", 18.0, "Gambar A.7 Flowchart deleteKarakter")

# ---------- privasi: tutup nomor HP asprak di screenshot diskusi ----------
# Nomor ditimpa langsung pada piksel gambar, jadi tidak tersisa di dalam docx maupun pdf.
gambar = [p for p in P if p._p.findall('.//' + qn('a:blip')) and P[P.index(p) - 1].text == "HASIL DISKUSI DENGAN ASPRAK"]
assert len(gambar) == 1
bagian = d.part.related_parts[gambar[0]._p.find('.//' + qn('a:blip')).get(qn('r:embed'))]
im = Image.open(io.BytesIO(bagian.blob)).convert("RGB")
assert im.size == (747, 849), im.size   # koordinat di bawah khusus untuk screenshot ini
g = ImageDraw.Draw(im)
g.rectangle((50, 4, 225, 34), fill=im.getpixel((300, 30)))
g.rounded_rectangle((57, 11, 210, 27), radius=4, fill=(90, 94, 92))
buf = io.BytesIO()
im.save(buf, "JPEG", quality=92)
bagian._blob = buf.getvalue()

d.core_properties.title = "Laporan Progress 2 - Kelompok 13"
d.core_properties.author = "Kelompok 13"
d.save(os.path.join(HERE, "Laporan_Progress2_Kelompok13.docx"))
print("ok")
