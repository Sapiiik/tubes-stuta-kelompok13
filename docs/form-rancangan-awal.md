# Bahan Isian Form Rancangan Awal — Kelompok 13

Teks siap copy-paste. Sesuaikan format dengan kolom form.

---

**Judul**
Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact

**Kelompok / Anggota**
Kelompok 13
- Abdullah Syafiq (103062500186)
- Andhika Setyo Pratikno (103062500183)

**Tipe MLL**
Multi Linked List Tipe A (hubungan M ke N; list relasi berada di dalam elemen list parent)

**Jenis List Parent**
Single Linked List — List Team (komposisi tim)

**Jenis List Child**
Single Linked List — List Karakter

---

**Deskripsi Kasus**

Dalam game Genshin Impact, pemain menyusun party yang berisi paling banyak 4 karakter. Pemain biasanya menyimpan beberapa komposisi tim untuk kebutuhan berbeda, misalnya tim National, Hyperbloom, atau Freeze. Satu karakter dapat dipakai di banyak tim (contoh: Xingqiu dipakai di tim National, Hyperbloom, dan Hu Tao Double Hydro). Sebaliknya, satu tim berisi beberapa karakter. Hubungan tim dan karakter karena itu bersifat banyak-ke-banyak (M ke N).

Program ini mengelola data tim dan karakter menggunakan Multi Linked List Tipe A. List Team menjadi list parent. Setiap elemen Team memiliki list relasi sendiri, dan setiap elemen relasi menunjuk ke satu elemen di List Karakter (list child). Data karakter tidak disalin ke setiap tim, cukup dirujuk melalui pointer, sehingga perubahan data karakter langsung terlihat di semua tim yang memakainya.

Aturan yang diterapkan program:
1. Satu tim berisi maksimal 4 karakter.
2. Satu karakter tidak boleh muncul dua kali di tim yang sama.
3. Satu karakter boleh dipakai di banyak tim.
4. ID tim dan ID karakter harus unik.
5. Menghapus tim tidak menghapus karakter; relasi milik tim tersebut ikut dihapus.
6. Menghapus karakter akan melepas karakter itu dari semua tim terlebih dahulu, baru karakter dihapus.

---

**Struktur Data (info element)**

Data Team (parent):
- idTeam : string — ID unik tim, contoh "T01"
- namaTeam : string — nama tim, contoh "National"
- archetype : string — jenis komposisi, contoh "Hyperbloom"
- targetFloor : integer — target lantai Spiral Abyss (1–12)
- rating : real (float) — penilaian tim oleh pemain (0.0–10.0)

Data Karakter (child):
- idKarakter : string — ID unik karakter, contoh "C03"
- nama : string — nama karakter, contoh "Xingqiu"
- elemen : string — Pyro / Hydro / Electro / Cryo / Anemo / Geo / Dendro
- role : string — Main DPS / Sub DPS / Support / Healer
- rarity : integer — 4 atau 5 (bintang)

Elemen Relasi (di dalam setiap Team):
- child : pointer ke elemen Karakter
- next : pointer ke relasi berikutnya

---

**Deskripsi Requirement (Spesifikasi Program)**

| No | Spesifikasi | Bobot | PIC | Penjelasan |
|---|---|---|---|---|
| a | Insert data team | 5 | Abdullah | Team baru dimasukkan sebagai elemen terakhir List Team setelah ID dicek unik dan data valid. |
| b | Insert data karakter | 5 | Dika | Karakter baru dimasukkan sebagai elemen terakhir List Karakter setelah ID dicek unik dan elemen/role/rarity valid. |
| c | Insert relasi (tambah karakter ke team) | 5 | Abdullah | Karakter dimasukkan ke list relasi team jika team dan karakter ada, karakter belum ada di team, dan team belum penuh (maks 4). |
| d | Delete team | 5 | Abdullah | Seluruh relasi milik team dihapus, lalu team dihapus. Data karakter tetap ada. |
| e | Delete karakter | 5 | Dika | Relasi yang menunjuk karakter tersebut di semua team dihapus terlebih dahulu, lalu karakter dihapus. |
| f | Delete relasi (keluarkan karakter dari team) | 5 | Dika | Elemen relasi yang menunjuk karakter tertentu dihapus dari list relasi team tertentu. |
| g | Find team | 5 | Abdullah | Mencari team berdasarkan ID. |
| h | Find karakter | 5 | Dika | Mencari karakter berdasarkan ID. |
| i | Find relasi | 5 | Abdullah | Mengecek apakah karakter tertentu menjadi anggota team tertentu. |
| j | Show all team | 5 | Abdullah | Menampilkan seluruh data team beserta jumlah anggotanya. |
| k | Show all karakter | 5 | Dika | Menampilkan seluruh data karakter. |
| l | Show karakter dari team tertentu | 5 | Abdullah | Menampilkan anggota (slot 1–4) dari satu team. |
| m | Show setiap team beserta karakternya | 5 | Abdullah | Menampilkan semua team, masing-masing dengan daftar anggotanya. |
| n | Show setiap karakter beserta team yang memakainya | 10 | Dika | Menampilkan semua karakter, masing-masing dengan daftar team yang memakainya. |
| o | Show team yang memakai karakter tertentu | 5 | Dika | Menampilkan semua team yang berisi satu karakter tertentu. |
| p | Count relasi setiap team | 5 | Abdullah | Menghitung jumlah anggota setiap team (n/4). |
| q | Count relasi karakter tertentu | 5 | Dika | Menghitung jumlah team yang memakai satu karakter tertentu. |
| r | Count karakter tanpa relasi | 5 | Dika | Menghitung karakter yang belum dipakai di team mana pun. |
| s | Edit relasi (ganti karakter di team) | 5 | Abdullah | Mengganti satu anggota team dengan karakter lain tanpa mengubah jumlah anggota. |

---

**Pembagian Tugas**

Abdullah Syafiq — 50%
- Membuat struktur data dan List Team (parent) beserta list relasi
- Spesifikasi a, c, d, g, i, j, l, m, p, s

Andhika Setyo Pratikno — 50%
- Membuat struktur data dan List Karakter (child)
- Spesifikasi b, e, f, h, k, n, o, q, r

Dikerjakan bersama: menu utama program dan data awal (dummy).

**Target Progress 1 (40%)**: spesifikasi a, b, c, f, g, h, i, j, k sudah berjalan.
