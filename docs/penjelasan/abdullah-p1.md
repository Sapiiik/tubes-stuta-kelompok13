# Penjelasan Progress 1 - Lane Abdullah (Team + Relasi)

File: `src/team.cpp`. Spec yang dibahas: a, c, g, i, j (+ helper `countRelasiTeam`, `destroyListTeam`).

Data dummy yang dipakai di contoh:

- ListTeam: `T01 National` -> `T02 Hyperbloom` -> nullptr
- ListKarakter: `C01 Bennett` -> `C02 Xiangling` -> `C03 Xingqiu` -> `C04 Raiden` -> `C05 Nahida` -> nullptr
- T01 National berisi 3 relasi: `R1(child=C01)` -> `R2(child=C02)` -> `R3(child=C03)` -> nullptr
- T02 Hyperbloom belum punya anggota (`firstRelasi == nullptr`)

---

## a. insertTeam

**Alur pointer** (contoh insert `T03 Freeze`, floor 12, rating 8.5):

1. `X.idTeam` tidak kosong -> lanjut.
2. `findTeam(L, "T03")` menyusuri T01 -> T02 -> nullptr, hasil nullptr -> ID unik.
3. `isTargetFloorValid(12)` dan `isRatingValid(8.5)` true.
4. `allocateTeam(X)`: `P = new elmTeam`, `P->info = X`, `P->firstRelasi = nullptr`, `P->next = nullptr`.
5. `insertLastTeam`: `Q = L.first` (T01), maju sampai `Q->next == nullptr` (T02), lalu `Q->next = P`.
6. Hasil: T01 -> T02 -> T03 -> nullptr.

**Kasus tepi:**

- List kosong: `L.first = P` langsung.
- ID/namaTeam/archetype kosong, floor di luar 1..12, atau rating di luar 0..10 (termasuk NaN) -> `INS_DATA_TIDAK_VALID`. Validasi dicek dulu, baru ID duplikat (urutan sama dengan insertKarakter).
- ID duplikat -> `INS_ID_DUPLIKAT`.
- Semua gagal ditolak SEBELUM `new`, jadi tidak ada memori bocor.

**Pertanyaan viva:**

1. *Kenapa `new` dilakukan setelah validasi?* Kalau `new` dulu lalu ditolak, node itu tidak pernah masuk list dan tidak pernah di-`delete` -> memory leak.
2. *Kenapa insert last, bukan insert first?* Supaya urutan tampilan sama dengan urutan input. Biayanya O(n) per insert, masih wajar untuk jumlah team kecil.

---

## c. insertRelasi

**Alur pointer** (contoh tambah `C04 Raiden` ke `T01`):

1. `P = findTeam(LT, "T01")` -> alamat T01.
2. `C = findKarakter(LK, "C04")` -> alamat node Raiden di ListKarakter.
3. `findRelasi(P, C)` membandingkan `R1->child`, `R2->child`, `R3->child` dengan C -> tidak ada yang sama -> nullptr.
4. `countRelasiTeam(P)` = 3 < 4 -> lolos.
5. `R = allocateRelasi(C)`: `R->child = C`, `R->next = nullptr`.
6. `insertLastRelasi(P, R)`: jalan R1 -> R2 -> R3, lalu `R3->next = R`.
7. Hasil: T01: R1(C01) -> R2(C02) -> R3(C03) -> R(C04) -> nullptr. Team sekarang 4/4.

**Kasus tepi (urutan cek sesuai header):**

- Team tidak ada -> `REL_TEAM_TIDAK_ADA`.
- Karakter tidak ada -> `REL_KARAKTER_TIDAK_ADA`.
- Karakter sudah di team -> `REL_DUPLIKAT`.
- Team penuh (4/4, misal insert C05 setelah langkah di atas) -> `REL_TEAM_PENUH`.
- Team tanpa anggota (T02): `insertLastRelasi` set `P->firstRelasi = R`.
- Tidak ada `new` sebelum semua cek lolos.

**Pertanyaan viva:**

1. *Apakah node karakter disalin ke relasi?* Tidak. Relasi hanya menyimpan alamat (`child`). Satu karakter bisa dipakai banyak team tanpa duplikasi data.
2. *Kenapa cek duplikat sebelum cek penuh?* Pesan error lebih tepat: kalau karakter sudah ada di team penuh, user diberi tahu "sudah anggota", bukan "penuh". Keduanya tetap menolak tanpa alokasi.

---

## g. findTeam

**Alur pointer** (cari `T02`):

1. `P = L.first` (T01). `T01 != T02` -> `P = P->next`.
2. `P` = T02, ID cocok -> loop berhenti, return alamat T02.

**Kasus tepi:**

- List kosong: `P = nullptr` sejak awal, loop tidak jalan, return nullptr.
- Tidak ketemu: P maju sampai nullptr, return nullptr.
- Elemen pertama/terakhir: tertangani oleh loop yang sama.

**Pertanyaan viva:**

1. *Kenapa kondisi `P != nullptr` ditulis di kiri?* Short-circuit `&&`: kalau P nullptr, `P->info` tidak dievaluasi, jadi tidak ada akses pointer null.
2. *Kenapa parameter `const ListTeam &`?* Fungsi hanya membaca; `&` menghindari copy struct, `const` mencegah perubahan tidak sengaja.

---

## i. findRelasi

**Alur pointer** (`findRelasi(T01, C02)`):

1. P dan C tidak null -> `R = P->firstRelasi` (R1).
2. `R1->child` = C01 != C02 -> `R = R2`.
3. `R2->child` == C02 -> return R2.

**Kasus tepi:**

- P atau C nullptr -> return nullptr (aman dipanggil dengan hasil find yang gagal).
- Team tanpa anggota (T02) -> `firstRelasi` nullptr, return nullptr.
- Karakter ada tapi bukan anggota (C05 di T01) -> return nullptr.

**Pertanyaan viva:**

1. *Kenapa membandingkan alamat, bukan `idKarakter`?* Alamat unik per node dan langsung tersedia di `child`; tidak perlu dereference. Dua karakter dengan ID sama tidak mungkin karena insert karakter menolak duplikat.
2. *Kenapa return `adrRelasi`, bukan bool?* Pemanggil (spec f, s) butuh alamat node relasinya untuk dihapus/diedit, bukan sekadar ya/tidak.

---

## j. showAllTeam

**Alur pointer:**

1. List kosong -> cetak "Belum ada team." lalu return.
2. Cetak header tabel (setw).
3. `P = L.first`; tiap iterasi cetak info P + `countRelasiTeam(P)` + "/4", lalu `P = P->next`, sampai nullptr.

Contoh output:

```
No  ID      Nama Team         Archetype     Floor  Rating  Anggota
------------------------------------------------------------------
1   T01     National          National      12     9.0     3/4
2   T02     Hyperbloom        Hyperbloom    11     8.0     0/4
```

**Kasus tepi:**

- List kosong ditangani di awal.
- Team tanpa anggota tampil 0/4.
- Format `fixed`/`setprecision` dikembalikan ke semula setelah cetak, supaya output fungsi lain tidak ikut berubah.

**Pertanyaan viva:**

1. *Dari mana angka n/4?* `countRelasiTeam(P)` menghitung node di list relasi P (O(n), n <= 4). Tidak disimpan sebagai field supaya tidak bisa tidak sinkron dengan isi list.
2. *Apakah showAllTeam mengubah list?* Tidak. Parameter `const ListTeam &`, hanya traversal baca.

---

## Catatan helper

- `deleteAllRelasi`: simpan `R->next` ke `berikut` sebelum `deallocateRelasi(R)`, karena setelah delete R tidak boleh diakses. Akhirnya `P->firstRelasi = nullptr`. Karakter tidak dihapus.
- `destroyListTeam`: untuk tiap team, `deleteAllRelasi` dulu, baru `deallocateTeam`. Dipanggil sebelum `destroyListKarakter`.
- `deallocateTeam` / `deallocateRelasi` menerima pointer by reference dan set `nullptr` setelah `delete`.
