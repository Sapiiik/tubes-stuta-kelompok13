// build_laporan_p1.js
// Generator Laporan_Progress1_Kelompok13.docx (docx-js).
// Jalankan dari folder yang punya node_modules/docx:  node build_laporan_p1.js <folder_output>
const fs = require("fs");
const path = require("path");
const {
  Document, Packer, Paragraph, TextRun, Table, TableRow, TableCell, ImageRun,
  AlignmentType, WidthType, BorderStyle, ShadingType, LevelFormat, HeadingLevel,
  PageBreak, Footer, PageNumber, VerticalAlign,
} = require("docx");

const OUT_DIR = process.argv[2] || __dirname;
const IMG = fs.readFileSync(path.join(OUT_DIR, "diagram_mll_tipeA.png"));

const FONT = "Calibri";
const CONTENT_W = 9638; // A4 (11906) - margin 2 x 1134
const border = { style: BorderStyle.SINGLE, size: 4, color: "808080" };
const borders = { top: border, bottom: border, left: border, right: border };
const HEAD_FILL = "D9D9D9";

// ---------- helper ----------
function p(text, opts = {}) {
  const runs = Array.isArray(text) ? text : [new TextRun({ text, ...(opts.run || {}) })];
  return new Paragraph({
    children: runs,
    alignment: opts.align || AlignmentType.JUSTIFIED,
    spacing: { after: opts.after ?? 120, before: opts.before ?? 0, line: 276 },
    ...(opts.numbering ? { numbering: opts.numbering } : {}),
    ...(opts.keepNext ? { keepNext: true } : {}),
  });
}
const t = (text, o = {}) => new TextRun({ text, ...o });
const b = (text) => new TextRun({ text, bold: true });
const bullet = (children, level = 0) =>
  p(typeof children === "string" ? [t(children)] : children, { numbering: { reference: "bullets", level }, after: 60 });
const h1 = (text) => new Paragraph({ heading: HeadingLevel.HEADING_1, children: [t(text)] });
const h2 = (text) => new Paragraph({ heading: HeadingLevel.HEADING_2, children: [t(text)] });

function cell(content, width, o = {}) {
  const paras = (Array.isArray(content) ? content : [content]).map((c) =>
    c instanceof Paragraph
      ? c
      : new Paragraph({
          alignment: o.align || AlignmentType.LEFT,
          spacing: { after: 0, line: 252 },
          children: [new TextRun({ text: String(c), bold: !!o.bold, size: o.size || 20, font: o.font || FONT })],
        })
  );
  return new TableCell({
    borders,
    width: { size: width, type: WidthType.DXA },
    shading: o.fill ? { fill: o.fill, type: ShadingType.CLEAR, color: "auto" } : undefined,
    margins: { top: 60, bottom: 60, left: 100, right: 100 },
    verticalAlign: o.vAlign || VerticalAlign.CENTER,
    columnSpan: o.span,
    children: paras,
  });
}

function table(widths, header, rows, o = {}) {
  const sum = widths.reduce((a, x) => a + x, 0);
  const hdr = new TableRow({
    tableHeader: true,
    cantSplit: true,
    children: header.map((h, i) => cell(h, widths[i], { bold: true, fill: HEAD_FILL, align: AlignmentType.CENTER, size: o.size })),
  });
  const body = rows.map(
    (r) =>
      new TableRow({
        cantSplit: true,
        height: o.rowHeight ? { value: o.rowHeight, rule: "atLeast" } : undefined,
        children: r.map((c, i) =>
          cell(c, widths[i], {
            size: o.size,
            align: (o.center || []).includes(i) ? AlignmentType.CENTER : AlignmentType.LEFT,
            fill: o.fillFn ? o.fillFn(r, i) : undefined,
            vAlign: o.vTop ? VerticalAlign.TOP : VerticalAlign.CENTER,
          })
        ),
      })
  );
  return new Table({ width: { size: sum, type: WidthType.DXA }, columnWidths: widths, rows: [hdr, ...body] });
}

function code(lines) {
  return new Table({
    width: { size: CONTENT_W, type: WidthType.DXA },
    columnWidths: [CONTENT_W],
    rows: [
      new TableRow({
        children: [
          new TableCell({
            borders,
            width: { size: CONTENT_W, type: WidthType.DXA },
            shading: { fill: "F2F2F2", type: ShadingType.CLEAR, color: "auto" },
            margins: { top: 80, bottom: 80, left: 140, right: 140 },
            children: lines.map(
              (l) => new Paragraph({ spacing: { after: 0, line: 240 }, children: [new TextRun({ text: l || " ", font: "Consolas", size: 17 })] })
            ),
          }),
        ],
      }),
    ],
  });
}
const gap = (after = 120) => new Paragraph({ spacing: { after }, children: [] });
const caption = (text) => p([t(text, { italics: true, size: 20 })], { align: AlignmentType.CENTER, after: 200 });

// ---------- data ----------
const teams = [
  ["T01", "National", "National", "12", "9.0", "C01 Xiangling, C02 Bennett, C03 Xingqiu, C04 Chongyun", "4/4"],
  ["T02", "Hyperbloom", "Hyperbloom", "12", "9.5", "C05 Nahida, C06 Raiden Shogun, C03 Xingqiu, C07 Yelan", "4/4"],
  ["T03", "Freeze Ayaka", "Freeze", "12", "9.2", "C08 Kamisato Ayaka, C09 Shenhe, C10 Kaedehara Kazuha, C11 Sangonomiya Kokomi", "4/4"],
  ["T04", "Hu Tao Double Hydro", "Vaporize", "12", "9.3", "C12 Hu Tao, C03 Xingqiu, C07 Yelan, C13 Zhongli", "4/4"],
  ["T05", "Mono Geo", "Mono Geo", "11", "8.0", "C14 Noelle, C13 Zhongli, C15 Albedo", "3/4"],
];
const chars = [
  ["C01", "Xiangling", "Pyro", "Sub DPS", "4", "T01"],
  ["C02", "Bennett", "Pyro", "Support", "4", "T01"],
  ["C03", "Xingqiu", "Hydro", "Sub DPS", "4", "T01, T02, T04"],
  ["C04", "Chongyun", "Cryo", "Sub DPS", "4", "T01"],
  ["C05", "Nahida", "Dendro", "Sub DPS", "5", "T02"],
  ["C06", "Raiden Shogun", "Electro", "Main DPS", "5", "T02"],
  ["C07", "Yelan", "Hydro", "Sub DPS", "5", "T02, T04"],
  ["C08", "Kamisato Ayaka", "Cryo", "Main DPS", "5", "T03"],
  ["C09", "Shenhe", "Cryo", "Support", "5", "T03"],
  ["C10", "Kaedehara Kazuha", "Anemo", "Support", "5", "T03"],
  ["C11", "Sangonomiya Kokomi", "Hydro", "Healer", "5", "T03"],
  ["C12", "Hu Tao", "Pyro", "Main DPS", "5", "T04"],
  ["C13", "Zhongli", "Geo", "Support", "5", "T04, T05"],
  ["C14", "Noelle", "Geo", "Main DPS", "4", "T05"],
  ["C15", "Albedo", "Geo", "Sub DPS", "5", "T05"],
  ["C16", "Fischl", "Electro", "Sub DPS", "4", "Belum punya relasi"],
  ["C17", "Furina", "Hydro", "Sub DPS", "5", "Belum punya relasi"],
  ["C18", "Gorou", "Geo", "Support", "4", "Belum punya relasi"],
  ["C19", "Kirara", "Dendro", "Support", "4", "Tidak dimuat di data awal; hanya contoh input demo spec b"],
];

// [no, nama, bobot, pic, penjelasan, fungsi, status]
const specs = [
  ["a", "Insert data team", "5", "Abdullah", "Team baru dimasukkan sebagai elemen terakhir List Team setelah data divalidasi (ID, namaTeam, dan archetype tidak kosong, targetFloor bernilai 1 sampai 12, rating bernilai 0.0 sampai 10.0), lalu ID dicek unik. Alokasi node dilakukan setelah seluruh validasi lolos.", "insertTeam", "Selesai"],
  ["b", "Insert data karakter", "5", "Andhika", "Karakter baru dimasukkan sebagai elemen terakhir List Karakter setelah data divalidasi (ID dan nama tidak kosong, elemen, role, serta rarity 4 atau 5 valid), lalu ID dicek unik.", "insertKarakter", "Selesai"],
  ["c", "Insert relasi (tambah karakter ke team)", "5", "Abdullah", "Karakter ditambahkan ke akhir list relasi team. Urutan cek: team ada, karakter ada, karakter belum menjadi anggota team, dan team belum penuh (maksimal 4).", "insertRelasi", "Selesai"],
  ["d", "Delete data team", "5", "Abdullah", "Seluruh relasi milik team dihapus terlebih dahulu, kemudian elemen team dihapus. Data karakter tetap ada.", "deleteTeam", "Target P2"],
  ["e", "Delete data karakter", "5", "Andhika", "Relasi yang menunjuk karakter tersebut di semua team dihapus terlebih dahulu, kemudian karakter dihapus, sehingga tidak ada pointer yang menggantung.", "deleteKarakter", "Target P2"],
  ["f", "Delete relasi (keluarkan karakter dari team)", "5", "Andhika", "Elemen relasi yang menunjuk karakter tertentu dihapus dari list relasi team tertentu (kasus elemen pertama, tengah, dan terakhir). Team dan karakter tetap ada.", "deleteRelasi", "Selesai"],
  ["g", "Find data team", "5", "Abdullah", "Mencari team berdasarkan idTeam; mengembalikan alamat elemen atau nullptr bila tidak ditemukan.", "findTeam", "Selesai"],
  ["h", "Find data karakter", "5", "Andhika", "Mencari karakter berdasarkan idKarakter; mengembalikan alamat elemen atau nullptr bila tidak ditemukan.", "findKarakter", "Selesai"],
  ["i", "Find relasi", "5", "Abdullah", "Mengecek apakah karakter tertentu menjadi anggota team tertentu dengan membandingkan alamat pointer child.", "findRelasi", "Selesai"],
  ["j", "Show all data team", "5", "Abdullah", "Menampilkan seluruh data team sesuai urutan input beserta jumlah anggota (n/4).", "showAllTeam", "Selesai"],
  ["k", "Show all data karakter", "5", "Andhika", "Menampilkan seluruh data karakter sesuai urutan input.", "showAllKarakter", "Selesai"],
  ["l", "Show karakter dari team tertentu", "5", "Abdullah", "Menampilkan anggota (slot 1 sampai 4) dari satu team.", "showKarakterDariTeam", "Target P2"],
  ["m", "Show setiap team beserta karakternya", "5", "Abdullah", "Menampilkan semua team, masing-masing dengan daftar anggotanya.", "showTeamDanKarakter", "Target P2"],
  ["n", "Show setiap karakter beserta team yang memakainya", "10", "Andhika", "Menampilkan semua karakter, masing-masing dengan daftar team yang memakainya (menyapu list relasi semua team karena child tidak memiliki back-pointer).", "showKarakterDanTeam", "Target P3"],
  ["o", "Show team yang memakai karakter tertentu", "5", "Andhika", "Menampilkan semua team yang berisi satu karakter tertentu.", "showTeamDariKarakter", "Target P2"],
  ["p", "Count relasi setiap team", "5", "Abdullah", "Menghitung dan menampilkan jumlah anggota setiap team (n/4). Fungsi hitung countRelasiTeam sudah tersedia dan dipakai spec c dan j; tampilan untuk semua team menyusul.", "countRelasiTeam, showCountRelasiSemuaTeam", "Target P3"],
  ["q", "Count relasi karakter tertentu", "5", "Andhika", "Menghitung jumlah team yang memakai satu karakter tertentu.", "countRelasiKarakter", "Target P2"],
  ["r", "Count karakter tanpa relasi", "5", "Andhika", "Menghitung karakter yang belum dipakai di team mana pun (pada data awal: Fischl, Furina, Gorou).", "countKarakterTanpaRelasi", "Target P2"],
  ["s", "Edit relasi (ganti karakter di team)", "5", "Abdullah", "Mengganti satu anggota team dengan karakter lain tanpa mengubah jumlah anggota (pointer child diganti di tempat; team 4/4 tetap boleh).", "editRelasi", "Target P3"],
];

// ---------- isi ----------
const children = [];

// Sampul
children.push(
  gap(1200),
  p([t("LAPORAN PROGRESS 1", { bold: true, size: 32 })], { align: AlignmentType.CENTER, after: 120 }),
  p([t("TUGAS BESAR STRUKTUR DATA", { bold: true, size: 28 })], { align: AlignmentType.CENTER, after: 600 }),
  p([t("Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact", { bold: true, size: 30, color: "000000" })], { align: AlignmentType.CENTER, after: 200 }),
  p([t("Multi Linked List Tipe A", { size: 24 })], { align: AlignmentType.CENTER, after: 900 }),
  p([t("Kelompok 13", { bold: true, size: 26 })], { align: AlignmentType.CENTER, after: 240 }),
);
children.push(
  new Table({
    width: { size: 6400, type: WidthType.DXA },
    alignment: AlignmentType.CENTER,
    columnWidths: [4000, 2400],
    rows: [
      new TableRow({ children: [cell("Nama", 4000, { bold: true, fill: HEAD_FILL, align: AlignmentType.CENTER, size: 22 }), cell("NIM", 2400, { bold: true, fill: HEAD_FILL, align: AlignmentType.CENTER, size: 22 })] }),
      new TableRow({ children: [cell("Abdullah Syafiq", 4000, { size: 22 }), cell("103062500186", 2400, { size: 22, align: AlignmentType.CENTER })] }),
      new TableRow({ children: [cell("Andhika Setyo Pratikno", 4000, { size: 22 }), cell("103062500183", 2400, { size: 22, align: AlignmentType.CENTER })] }),
    ],
  }),
  gap(300),
  p([t("Mata Kuliah: Struktur Data", { size: 22 })], { align: AlignmentType.CENTER, after: 60 }),
  p([t("Kelas: S1IT-KJ-25-04", { size: 22 })], { align: AlignmentType.CENTER, after: 60 }),
  p([t("Asisten Praktikum: Wulang Dhanadipa", { size: 22 })], { align: AlignmentType.CENTER, after: 700 }),
  p([t("PROGRAM STUDI S1 TEKNOLOGI INFORMASI", { bold: true, size: 24 })], { align: AlignmentType.CENTER, after: 60 }),
  p([t("TAHUN AKADEMIK 2026/2027 SEMESTER GANJIL", { bold: true, size: 24 })], { align: AlignmentType.CENTER, after: 60 }),
  p([t("6 Desember 2026", { size: 22 })], { align: AlignmentType.CENTER, after: 60 }),
  new Paragraph({ children: [new PageBreak()] })
);

// 1. Judul
children.push(
  h1("1. Judul"),
  p([b("Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact")]),
  h2("1.1 Deskripsi Kasus"),
  p("Dalam game Genshin Impact, pemain menyusun party yang berisi paling banyak 4 karakter. Pemain biasanya menyimpan beberapa komposisi tim untuk kebutuhan berbeda, misalnya tim National, Hyperbloom, atau Freeze. Satu karakter dapat dipakai di banyak tim (contoh: Xingqiu dipakai di tim National, Hyperbloom, dan Hu Tao Double Hydro). Sebaliknya, satu tim berisi beberapa karakter. Hubungan tim dan karakter karena itu bersifat banyak-ke-banyak (M ke N)."),
  p("Program ini mengelola data tim dan karakter menggunakan Multi Linked List Tipe A dalam bahasa C++. List Team menjadi list parent. Setiap elemen Team memiliki list relasi sendiri, dan setiap elemen relasi menunjuk ke satu elemen di List Karakter (list child). Data karakter tidak disalin ke setiap tim, cukup dirujuk melalui pointer, sehingga perubahan data karakter langsung terlihat di semua tim yang memakainya."),
  h2("1.2 Aturan Program"),
  bullet("Satu tim berisi maksimal 4 karakter (konstanta MAX_ANGGOTA = 4)."),
  bullet("Satu karakter tidak boleh muncul dua kali di tim yang sama."),
  bullet("Satu karakter boleh dipakai di banyak tim (sisi M ke N)."),
  bullet("ID tim dan ID karakter harus unik."),
  bullet("Data wajib terisi dan valid: ID, nama, dan archetype tim tidak boleh kosong, target floor 1 sampai 12, rating 0.0 sampai 10.0; ID dan nama karakter tidak boleh kosong, elemen dan role sesuai daftar, rarity 4 atau 5."),
  bullet("Menghapus tim tidak menghapus karakter; relasi milik tim tersebut ikut dihapus."),
  bullet("Menghapus karakter akan melepas karakter itu dari semua tim terlebih dahulu, baru karakter dihapus."),
  gap(60),
);

// 2-4
children.push(
  h1("2. Tipe MLL"),
  p([b("Tipe A. "), t("Hubungan antara data pada list parent (Team) dan data pada list child (Karakter) dihubungkan oleh list relasi yang berada di dalam setiap elemen list parent. Hubungannya M ke N: satu team berisi banyak karakter, dan satu karakter dapat menjadi anggota banyak team. Elemen relasi hanya menyimpan pointer child ke elemen Karakter dan pointer next ke relasi berikutnya; elemen Karakter tidak memiliki back-pointer ke team.")]),
  h1("3. Jenis List Parent"),
  p([b("Single Linked List "), t("(List Team / Team Comp). Setiap elemen memiliki info team, pointer firstRelasi (kepala list relasi milik team tersebut), dan pointer next ke team berikutnya. Elemen baru disisipkan di akhir list (insert last).")]),
  h1("4. Jenis List Child"),
  p([b("Single Linked List "), t("(List Karakter). Setiap elemen memiliki info karakter dan pointer next ke karakter berikutnya. Elemen baru disisipkan di akhir list (insert last).")]),
);

// 5. Model MLL
children.push(
  new Paragraph({ children: [new PageBreak()] }),
  h1("5. Model MLL"),
  p("Gambar berikut menunjukkan model Multi Linked List Tipe A dengan data awal program. List Team berada di atas, list relasi turun dari setiap team, dan List Karakter berada di bawah. Pointer child pada relasi menunjuk langsung ke elemen List Karakter. Karakter C03 Xingqiu ditunjuk oleh relasi milik T01 National dan T02 Hyperbloom (juga T04, tidak digambar), yang memperlihatkan hubungan M ke N.", { keepNext: true }),
  new Paragraph({
    alignment: AlignmentType.CENTER,
    spacing: { after: 60 },
    keepNext: true,
    children: [new ImageRun({ type: "png", data: IMG, transformation: { width: 640, height: 385 }, altText: { title: "Model MLL Tipe A", description: "Diagram Multi Linked List Tipe A: List Team, list relasi, List Karakter", name: "diagram_mll_tipeA" } })],
  }),
  caption("Gambar 1. Model MLL Tipe A (T01 dan T02 digambar lengkap; T03 sampai T05 serta C08 sampai C18 diringkas)."),
  p("Deklarasi tipe data yang dipakai program (berkas src/mll_types.h):", { keepNext: true }),
  code([
    "const int MAX_ANGGOTA = 4;   // batas karakter per team",
    "typedef struct elmTeam     *adrTeam;",
    "typedef struct elmRelasi   *adrRelasi;",
    "typedef struct elmKarakter *adrKarakter;",
    "",
    "struct elmKarakter { infoKarakter info; adrKarakter next; };   // child, tanpa back-pointer",
    "struct ListKarakter { adrKarakter first; };",
    "",
    "struct elmRelasi { adrKarakter child; adrRelasi next; };       // relasi di dalam Team",
    "",
    "struct elmTeam { infoTeam info; adrRelasi firstRelasi; adrTeam next; };  // parent",
    "struct ListTeam { adrTeam first; };",
  ]),
  gap(),
);

// 6. Data Team
children.push(
  new Paragraph({ children: [new PageBreak()] }),
  h1("6. Data Team Comp"),
  p("Info elemen parent (struct infoTeam) terdiri atas 5 atribut, dua di antaranya bertipe integer dan real:", { keepNext: true }),
  table([1700, 1300, 6638], ["Atribut", "Tipe", "Keterangan"], [
    ["idTeam", "string", "ID unik tim, contoh \"T01\""],
    ["namaTeam", "string", "Nama tim, contoh \"National\""],
    ["archetype", "string", "Jenis komposisi: National, Hyperbloom, Freeze, Vaporize, Mono Geo, dan lain-lain"],
    ["targetFloor", "int", "Target lantai Spiral Abyss (1 sampai 12)"],
    ["rating", "float", "Penilaian tim oleh pemain (0.0 sampai 10.0)"],
  ]),
  gap(),
  p("Data awal (dummy) List Team yang dimuat saat program dijalankan, dengan total 19 relasi:", { keepNext: true }),
  table([650, 1650, 1250, 800, 750, 3888, 650], ["ID", "namaTeam", "archetype", "Floor", "Rating", "Anggota (urutan slot)", "Isi"], teams, { center: [0, 3, 4, 6], size: 19 }),
  gap(),
);

// 7. Data Karakter
children.push(
  new Paragraph({ children: [new PageBreak()] }),
  h1("7. Data Karakter"),
  p("Info elemen child (struct infoKarakter) terdiri atas 5 atribut, satu di antaranya bertipe integer:", { keepNext: true }),
  table([1700, 1300, 6638], ["Atribut", "Tipe", "Keterangan"], [
    ["idKarakter", "string", "ID unik karakter, contoh \"C03\""],
    ["nama", "string", "Nama karakter, contoh \"Xingqiu\""],
    ["elemen", "string", "Pyro / Hydro / Electro / Cryo / Anemo / Geo / Dendro"],
    ["role", "string", "Main DPS / Sub DPS / Support / Healer"],
    ["rarity", "int", "4 atau 5 (bintang)"],
  ]),
  gap(),
  p("Data karakter (C01 sampai C18 dimuat sebagai data awal; C19 hanya dipakai sebagai contoh input saat demo spec b):", { keepNext: true }),
  table([650, 2150, 1100, 1250, 850, 3638], ["ID", "Nama", "Elemen", "Role", "Rarity", "Dipakai di team"], chars, {
    center: [0, 4], size: 19,
  }),
  p([t("Keterangan: Fischl, Furina, dan Gorou sengaja belum dimasukkan ke team mana pun pada data awal, untuk menguji spec r. Kirara (C19) tidak dimuat di data awal dan dipakai sebagai contoh input karakter baru. Xingqiu dipakai di 3 team dan Zhongli di 2 team, untuk menguji spec n, o, dan q.", { italics: true, size: 20 })], { before: 80 }),
);

// 8. Spesifikasi
const specRows = specs.map((s) => [
  s[0], s[1], s[2], s[3],
  new Paragraph({ spacing: { after: 0, line: 252 }, children: [t(s[4], { size: 19 }), t("  Fungsi: ", { size: 19, bold: true }), t(s[5] + "()", { size: 18, font: "Consolas" })] }),
  s[6],
]);
children.push(
  new Paragraph({ children: [new PageBreak()] }),
  h1("8. Spesifikasi Program"),
  p("Spesifikasi diambil dari ketentuan MLL Tipe A dan disesuaikan dengan kasus. Kolom Status P1 menunjukkan kondisi kode pada pengumpulan Progress 1.", { keepNext: true }),
  table([450, 1800, 800, 1050, 4438, 1100], ["No", "Spesifikasi", "Bobot", "PIC", "Penjelasan", "Status P1"], specRows, {
    center: [0, 2, 3, 5], size: 19, vTop: false,
  }),
  gap(),
  h2("8.1 Ringkasan Progres Kode"),
  table([2600, 3300, 1100, 2638], ["Tahap", "Spesifikasi", "Poin", "Status"], [
    ["Progress 1 (target 40%)", "a, b, c, f, g, h, i, j, k", "45", "Selesai"],
    ["Progress 2 (target 80%)", "d, e, l, m, o, q, r", "35", "Belum dikerjakan"],
    ["Progress 3 (target 100%)", "n, p, s", "20", "Belum dikerjakan"],
    ["Total", "19 spesifikasi", "100", ""],
  ], { center: [2], size: 20 }),
  gap(80),
  p("Pada Progress 1, 9 dari 19 spesifikasi sudah diimplementasikan dengan bobot 45 dari 100 poin, sehingga target minimal 40% terpenuhi. Spesifikasi i (find relasi) dimajukan dari rencana awal karena dibutuhkan oleh spesifikasi c dan f. Rinciannya: Abdullah 25 poin (a, c, g, i, j) dan Andhika 20 poin (b, f, h, k)."),
  p("Kode program disusun dalam folder src/: mll_types.h berisi deklarasi tipe data, team.h dan team.cpp berisi List Team beserta list relasinya, karakter.h dan karakter.cpp berisi List Karakter, dan main.cpp berisi menu serta data awal. Menu untuk spesifikasi Progress 2 dan 3 sudah disiapkan, tetapi untuk saat ini masih menampilkan pesan bahwa fitur belum tersedia. Program sudah berhasil di-compile tanpa error dan sudah kami uji coba pada berbagai kondisi, antara lain input yang tidak valid, ID yang sama, karakter yang dimasukkan dua kali ke team yang sama, batas 4 anggota per team, serta menghapus anggota di awal, tengah, dan akhir list relasi."),
);

// 9. Kontribusi
children.push(
  new Paragraph({ children: [new PageBreak()] }),
  h1("9. Persen Kontribusi Anggota dalam Tim"),
  table([3400, 1200, 5038], ["Anggota", "Persen", "Spesifikasi (PIC)"], [
    ["Abdullah Syafiq (103062500186)", "50%", "a, c, d, g, i, j, l, m, p, s (50 poin)"],
    ["Andhika Setyo Pratikno (103062500183)", "50%", "b, e, f, h, k, n, o, q, r (50 poin)"],
    ["Total", "100%", "19 spesifikasi (100 poin)"],
  ], { center: [1], size: 20 }),
  gap(80),
  p([b("Abdullah Syafiq: 50%")], { after: 60, keepNext: true }),
  bullet("Membuat struktur data List Team (parent) beserta list relasi di dalam elemen team."),
  bullet("Membuat insert data team (a), insert relasi (c), find team (g), find relasi (i), dan show all team (j). Status: selesai pada Progress 1."),
  bullet("Membuat delete team (d), show karakter dari team tertentu (l), dan show setiap team beserta karakternya (m). Target Progress 2."),
  bullet("Membuat count relasi setiap team (p) dan edit relasi (s). Target Progress 3."),
  p([b("Andhika Setyo Pratikno: 50%")], { after: 60, before: 120, keepNext: true }),
  bullet("Membuat struktur data List Karakter (child)."),
  bullet("Membuat insert data karakter (b), delete relasi (f), find karakter (h), dan show all karakter (k). Status: selesai pada Progress 1."),
  bullet("Membuat delete karakter (e), show team yang memakai karakter tertentu (o), count relasi karakter tertentu (q), dan count karakter tanpa relasi (r). Target Progress 2."),
  bullet("Membuat show setiap karakter beserta team yang memakainya (n). Target Progress 3."),
  p([b("Dikerjakan bersama: "), t("menu utama program dan data awal (dummy).")], { before: 120 }),
);

// 10. Bukti responsi
children.push(
  new Paragraph({ children: [new PageBreak()] }),
  h1("10. Bukti Responsi Tugas Besar"),
  p("Bukti responsi tugas besar bersama asisten dosen, asisten praktikum, ataupun dosen. Bukti responsi akan dilampirkan setelah pelaksanaan responsi.", { keepNext: true }),
  table([500, 1700, 2000, 3838, 1600], ["No", "Tanggal", "Asprak / Asdos / Dosen", "Catatan Responsi", "Paraf"], [
    ["1", "", "Wulang Dhanadipa", "", ""],
    ["2", "", "", "", ""],
    ["3", "", "", "", ""],
  ], { center: [0], size: 20, rowHeight: 900 }),
  gap(200),
  p([b("Tangkapan layar / foto responsi:")], { keepNext: true }),
  new Table({
    width: { size: CONTENT_W, type: WidthType.DXA },
    columnWidths: [CONTENT_W],
    rows: [new TableRow({
      height: { value: 5200, rule: "atLeast" },
      children: [new TableCell({
        borders: { top: { style: BorderStyle.DASHED, size: 6, color: "808080" }, bottom: { style: BorderStyle.DASHED, size: 6, color: "808080" }, left: { style: BorderStyle.DASHED, size: 6, color: "808080" }, right: { style: BorderStyle.DASHED, size: 6, color: "808080" } },
        width: { size: CONTENT_W, type: WidthType.DXA },
        verticalAlign: VerticalAlign.CENTER,
        children: [new Paragraph({ alignment: AlignmentType.CENTER, children: [t("(Tempel tangkapan layar atau foto responsi di sini)", { italics: true, color: "808080" })] })],
      })],
    })],
  }),
);

const doc = new Document({
  creator: "Kelompok 13",
  title: "Laporan Progress 1 - Kelompok 13",
  styles: {
    default: { document: { run: { font: FONT, size: 22 } } },
    paragraphStyles: [
      { id: "Heading1", name: "Heading 1", basedOn: "Normal", next: "Normal", quickFormat: true,
        run: { font: FONT, size: 28, bold: true, color: "000000" },
        paragraph: { spacing: { before: 280, after: 140 }, outlineLevel: 0, keepNext: true } },
      { id: "Heading2", name: "Heading 2", basedOn: "Normal", next: "Normal", quickFormat: true,
        run: { font: FONT, size: 24, bold: true, color: "000000" },
        paragraph: { spacing: { before: 200, after: 100 }, outlineLevel: 1, keepNext: true } },
    ],
  },
  numbering: {
    config: [{
      reference: "bullets",
      levels: [{ level: 0, format: LevelFormat.BULLET, text: "•", alignment: AlignmentType.LEFT,
        style: { paragraph: { indent: { left: 720, hanging: 360 } } } }],
    }],
  },
  sections: [{
    properties: { titlePage: true, page: { size: { width: 11906, height: 16838 }, margin: { top: 1134, bottom: 1134, left: 1134, right: 1134 } } },
    footers: {
      first: new Footer({ children: [new Paragraph({ children: [] })] }),
      default: new Footer({ children: [new Paragraph({ alignment: AlignmentType.CENTER, children: [t("Laporan Progress 1 - Kelompok 13 | Halaman ", { size: 18, color: "808080" }), new TextRun({ children: [PageNumber.CURRENT], size: 18, color: "808080" })] })] }),
    },
    children,
  }],
});

Packer.toBuffer(doc).then((buf) => {
  const out = path.join(OUT_DIR, "Laporan_Progress1_Kelompok13.docx");
  fs.writeFileSync(out, buf);
  console.log("saved", out);
});
