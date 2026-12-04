# Checklist Uji Manual Progress 1 — MLL Tipe A (Team Comp -> Karakter Genshin)

Kelompok 13 · Scope: spec **a, b, c, f, g, h, i, j, k** · Sumber kebenaran: `src/main.cpp`, `src/team.cpp`, `src/karakter.cpp`, `tests/test_main.cpp` (dibaca ulang 3 Des 2026, setelah fix B1–B4).

## Ringkasan status

- Build: **0 error, 0 warning** dengan `g++ -std=c++11 -Wall -Wextra`.
- Test otomatis: `test_main.exe` -> `SEMUA TEST LULUS (111 assert).`
- Perintah compile test (dari root project):

```
g++ -std=c++11 -Wall -Wextra -I src tests/test_main.cpp src/team.cpp src/karakter.cpp -o test_main.exe
.\test_main.exe
```

- Bug B1–B4 dan catatan N1–N4: **sudah diperbaiki** (lihat bagian Temuan). N5 tetap catatan.
- Kolom Hasil (Pass/Fail) di tiap TC tetap diisi oleh penguji saat uji manual. Jangan centang Pass tanpa output run nyata.

### Penanda verifikasi

Tiap TC punya baris `Verifikasi:` dengan satu atau lebih penanda:

- `Terverifikasi: test_main.exe (namaFungsi)` = perilaku logika dicakup assert di `tests/test_main.cpp`. Pesan layar dan format tabel tetap perlu dicek manual.
- `Terverifikasi: tubes.exe (input skrip)` = sudah dicoba dengan input berpipa ke `tubes.exe`, output sesuai.
- `Belum (uji manual)` = belum ada bukti run; wajib dicoba manual.

Bila sebagian TC belum tercakup, bagian itu ditulis setelah `sisa:`.

| Penanda | Jumlah TC (dari 68) |
|---|---|
| Terverifikasi: test_main.exe | 53 |
| Terverifikasi: tubes.exe (input skrip) | 8 |
| Belum (uji manual), tanpa penanda lain | 10 |

Tiga TC punya dua penanda (TC-P1-05, 15, 19), jadi 53 + 8 - 3 + 10 = 68. Banyak TC terverifikasi masih punya `sisa:` (pesan layar/format) yang perlu dicek manual.

Fungsi test di `tests/test_main.cpp`: `testListKosong`, `testInsertTeam` (a), `testInsertKarakter` (b), `testShow` (j, k), `testFind` (g, h, i), `testInsertRelasi` (c), `testDeleteRelasi` (f), plus `main` (destroy setelah modifikasi).

---

## 0. Cara memakai checklist

### Build

```
g++ -std=c++11 -Wall -Wextra -g -gdwarf-2 -fno-inline -static-libgcc -static-libstdc++ -o tubes.exe src/main.cpp src/team.cpp src/karakter.cpp
```

Jalankan dari root project: `.\tubes.exe`.

### Aturan input (sesuai `src/main.cpp:16-102`)

- Semua input dibaca **per baris** (`getline` di `bacaBaris`) lalu di-trim (spasi, tab, CR di awal/akhir dibuang).
- `bacaInt`: seluruh baris harus satu bilangan bulat utuh. Selain itu: `  [ERROR] Input harus bilangan bulat.` lalu prompt yang sama diulang. Contoh ditolak: `abc`, `4.5`, `12abc`, `99999999999` (overflow).
- `bacaFloat`: seluruh baris harus satu angka, desimal pakai titik. Selain itu: `  [ERROR] Input harus angka, desimal pakai titik (contoh 8.5).` lalu prompt diulang. Contoh ditolak: `9,5`, `9.5abc`, `abc`.
- ID dan teks di-trim: ` T01 ` sama dengan `T01`.
- EOF (`Ctrl+Z` lalu Enter di Windows, atau input redirect habis): tercetak `  [INFO] Input berakhir (EOF). Program ditutup.` sekali, form yang terpotong tidak di-insert, program keluar lewat destroy -> `Semua memori dibebaskan. Sampai jumpa!`, exit code 0.
- Pilihan menu/submenu di luar range: `  [ERROR] Pilihan tidak tersedia (0..N).` dengan N = 4 (Main Menu, Kelola Team, Kelola Karakter), 5 (Komposisi Tim), 6 (Laporan & Statistik).

### Konvensi langkah

- Setiap token di kolom Langkah = ketik lalu tekan Enter. Contoh: `1` -> `3` -> `T01`.
- `(Enter)` = tekan Enter tanpa mengetik apa pun (input kosong, atau menjawab `Tekan Enter untuk lanjut...`).
- Setiap TC **mulai dari Main Menu** (`Pilih menu > `) dan **berakhir di Main Menu**. Akhir tiap TC: `(Enter)` untuk `Tekan Enter untuk lanjut...`, lalu `0` untuk `[0] Kembali`. Bagian akhir ini tidak ditulis ulang di tiap TC, kecuali berbeda.
- Peta menu (persis `main.cpp`):
  - Main: `[1] Kelola Team`, `[2] Kelola Karakter`, `[3] Komposisi Tim`, `[4] Laporan & Statistik`, `[0] Keluar`
  - Kelola Team: `[1] Tambah team (a)`, `[2] Hapus team (d)`, `[3] Cari team (g)`, `[4] Tampil semua team (j)`
  - Kelola Karakter: `[1] Tambah karakter (b)`, `[2] Hapus karakter (e)`, `[3] Cari karakter (h)`, `[4] Tampil semua karakter (k)`
  - Komposisi Tim: `[1] Tambah karakter ke team (c)`, `[2] Keluarkan karakter dari team (f)`, `[3] Cek karakter di team (i)`, `[4] Tampil anggota team (l)`, `[5] Ganti karakter (s)`
  - Laporan & Statistik: `[1]` m, `[2]` n, `[3]` o, `[4]` p, `[5]` q, `[6]` r (semua belum tersedia di P1)
  - Urutan prompt Tambah team: `  ID Team      : ` -> `  Nama Team    : ` -> `  Archetype    : ` -> `  Target Floor (1..12): ` -> `  Rating (0.0..10.0): `
  - Urutan prompt Tambah karakter: `  ID Karakter : ` -> `  Nama        : ` -> Elemen (nomor, `  Pilih > `) -> Role (nomor, `  Pilih > `) -> `  Rarity (4/5): `
  - Nomor Elemen: 1 Pyro, 2 Hydro, 3 Electro, 4 Cryo, 5 Anemo, 6 Geo, 7 Dendro
  - Nomor Role: 1 Main DPS, 2 Sub DPS, 3 Support, 4 Healer
- Teks Expected disalin persis dari kode, termasuk 2 spasi di depan `[OK]`/`[ERROR]`/`[INFO]`/`Ditemukan`.

### Sesi

| Sesi | TC | State awal |
|---|---|---|
| Sesi 1 | TC-P1-01 s.d. TC-P1-59 | Program baru dijalankan (data dummy bersih). Jalankan **berurutan**, jangan restart: TC belakang bergantung pada state TC depan. |
| Sesi 2 | TC-P1-60 s.d. TC-P1-68 | **Restart program** (tutup sesi 1 lewat TC-P1-59, jalankan lagi). Tiap TC sesi 2 menyebut kalau perlu restart lagi. |

Kalau sesi 1 terputus di tengah, restart lalu ulangi dari TC-P1-01. State tidak bisa disusun ulang sebagian.

### State dummy awal (dari `muatDataDummy`, sesuai `docs/rancangan-awal.md`)

- 18 karakter C01–C18. C19 Kirara **tidak** dimuat.
- 5 team. T01–T04 penuh 4/4. T05 Mono Geo 3/4 (C14, C13, C15).
- 19 relasi. Xingqiu (C03) di T01, T02, T04. Zhongli (C13) di T04, T05. Fischl, Furina, Gorou belum dipakai.
- Posisi slot yang dipakai uji delete: C01 = slot 1 (first) T01; C03 = slot 3 (tengah) T02; C13 = slot 4 (last) T04.

---

## SESI 1 (data dummy bersih, jalankan berurutan)

### Grup 0 — Input menu aman (prasyarat semua spec)

**TC-P1-01** · Spec: input aman (main menu)
- Precondition: program baru jalan, Main Menu tampil.
- Langkah: `abc` -> `9` -> `-1`
- Expected:
  - setelah `abc`: `  [ERROR] Input harus bilangan bulat.` lalu prompt `Pilih menu > ` muncul lagi (banner menu tidak dicetak ulang, tidak loop tanpa henti, tidak crash)
  - setelah `9`: `  [ERROR] Pilihan tidak tersedia (0..4).` lalu Main Menu tampil lagi
  - setelah `-1`: `  [ERROR] Pilihan tidak tersedia (0..4).`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: tidak ada `Tekan Enter untuk lanjut...` di Main Menu. Tetap di Main Menu.

**TC-P1-02** · Spec: input aman (submenu)
- Precondition: Main Menu.
- Langkah: `1` -> `x` -> `9` -> `(Enter)` -> `0`
- Expected:
  - setelah `x`: `  [ERROR] Input harus bilangan bulat.` lalu `Pilih > ` lagi
  - setelah `9`: `  [ERROR] Pilihan tidak tersedia (0..4).` lalu `Tekan Enter untuk lanjut...`
  - kembali ke Main Menu setelah `0`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: tubes.exe (input skrip) untuk `9`; sisa: `x` Belum (uji manual)
- Catatan: submenu lain diuji di TC-P1-68.

### Grup j — Show all team (state awal)

**TC-P1-03** · Spec j
- Precondition: dummy bersih.
- Langkah: `1` -> `4`
- Expected (persis, urutan = urutan input):
```
No  ID      Nama Team             Archetype     Floor  Rating  Anggota
----------------------------------------------------------------------
1   T01     National              National      12     9.0     4/4
2   T02     Hyperbloom            Hyperbloom    12     9.5     4/4
3   T03     Freeze Ayaka          Freeze        12     9.2     4/4
4   T04     Hu Tao Double Hydro   Vaporize      12     9.3     4/4
5   T05     Mono Geo              Mono Geo      11     8.0     3/4
```
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testShow: isi, rating 1 desimal, `3/4`, urutan T01 < T05, format cout dipulihkan); sisa: tata letak kolom persis Belum (uji manual)
- Catatan: rating selalu 1 desimal di tabel. Kolom Anggota = `countRelasiTeam/4`.

### Grup k — Show all karakter (state awal)

**TC-P1-04** · Spec k
- Precondition: dummy bersih.
- Langkah: `2` -> `4`
- Expected (18 baris, C19 tidak ada):
```
No  ID      Nama                Elemen    Role      Rarity
-----------------------------------------------------------
1   C01     Xiangling           Pyro      Sub DPS   4*
2   C02     Bennett             Pyro      Support   4*
3   C03     Xingqiu             Hydro     Sub DPS   4*
4   C04     Chongyun            Cryo      Sub DPS   4*
5   C05     Nahida              Dendro    Sub DPS   5*
6   C06     Raiden Shogun       Electro   Main DPS  5*
7   C07     Yelan               Hydro     Sub DPS   5*
8   C08     Kamisato Ayaka      Cryo      Main DPS  5*
9   C09     Shenhe              Cryo      Support   5*
10  C10     Kaedehara Kazuha    Anemo     Support   5*
11  C11     Sangonomiya Kokomi  Hydro     Healer    5*
12  C12     Hu Tao              Pyro      Main DPS  5*
13  C13     Zhongli             Geo       Support   5*
14  C14     Noelle              Geo       Main DPS  4*
15  C15     Albedo              Geo       Sub DPS   5*
16  C16     Fischl              Electro   Sub DPS   4*
17  C17     Furina              Hydro     Sub DPS   5*
18  C18     Gorou               Geo       Support   4*
```
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testShow: isi `Sangonomiya Kokomi`, `4*`/`5*`, urutan C01 < C18); sisa: tata letak kolom persis Belum (uji manual)
- Catatan: tiap baris diakhiri spasi padding (setw(7) pada kolom Rarity); tidak terlihat di layar.

### Grup g — Find team

**TC-P1-05** · Spec g (ketemu, team penuh)
- Langkah: `1` -> `3` -> `T01`
- Expected: `  Ditemukan: T01 | National | National | Floor 12 | Rating 9.0 | Anggota 4/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind) + Terverifikasi: tubes.exe (input skrip; find ` T01 ` menghasilkan baris ini persis)
- Catatan: rating dicetak 1 desimal (`fixed << setprecision(1)`, main.cpp:208), sama dengan tabel j.

**TC-P1-06** · Spec g (ketemu, elemen terakhir, 3/4)
- Langkah: `1` -> `3` -> `T05`
- Expected: `  Ditemukan: T05 | Mono Geo | Mono Geo | Floor 11 | Rating 8.0 | Anggota 3/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: T05 elemen terakhir)
- Catatan: menguji traversal sampai elemen last.

**TC-P1-07** · Spec g (ketemu, rating desimal)
- Langkah: `1` -> `3` -> `T02`
- Expected: `  Ditemukan: T02 | Hyperbloom | Hyperbloom | Floor 12 | Rating 9.5 | Anggota 4/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: findTeam T02; testShow: `9.5`)
- Catatan:

**TC-P1-08** · Spec g (ID tidak ada)
- Langkah: `1` -> `3` -> `T99`
- Expected: `  [ERROR] Team T99 tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: T99)
- Catatan:

**TC-P1-09** · Spec g (case-sensitive)
- Langkah: `1` -> `3` -> `t01`
- Expected: `  [ERROR] Team t01 tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: t01)
- Catatan: ID dibandingkan persis setelah trim (`!=` pada std::string). Trim tidak mengubah huruf besar/kecil.

**TC-P1-10** · Spec g (ID kosong)
- Langkah: `1` -> `3` -> `(Enter)`
- Expected: `  [ERROR] Team  tidak ditemukan.` (dua spasi antara `Team` dan `tidak`)
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: tidak crash. Input berisi spasi saja juga di-trim menjadi kosong, hasil sama.

### Grup h — Find karakter

**TC-P1-11** · Spec h (ketemu)
- Langkah: `2` -> `3` -> `C03`
- Expected: `  Ditemukan: C03 | Xingqiu | Hydro | Sub DPS | 4*`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: findKarakter C03)
- Catatan:

**TC-P1-12** · Spec h (elemen last)
- Langkah: `2` -> `3` -> `C18`
- Expected: `  Ditemukan: C18 | Gorou | Geo | Support | 4*`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: C18 elemen terakhir)
- Catatan:

**TC-P1-13** · Spec h (belum ada: C19 belum dimuat)
- Langkah: `2` -> `3` -> `C19`
- Expected: `  [ERROR] Karakter C19 tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: C99 tidak ada, setara)
- Catatan:

**TC-P1-14** · Spec h (case-sensitive)
- Langkah: `2` -> `3` -> `c03`
- Expected: `  [ERROR] Karakter c03 tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: c03)
- Catatan:

### Grup a — Insert team

Catatan urutan cek `insertTeam` (team.cpp:68-75): data tidak valid dulu (ID kosong, nama kosong, archetype kosong, floor di luar 1..12, rating di luar 0.0..10.0 atau NaN), baru ID duplikat. Urutan ini **sama** dengan `insertKarakter`.

**TC-P1-15** · Spec a (ID duplikat, data valid)
- Langkah: `1` -> `1` -> `T01` -> `National Copy` -> `National` -> `12` -> `9`
- Expected: `  [ERROR] ID team sudah dipakai.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: T01 duplikat) + Terverifikasi: tubes.exe (input skrip; ` T01 ` -> pesan ini)
- Catatan: cek di TC-P1-22 jumlah team masih 5 (+T06).

**TC-P1-16** · Spec a (ID duplikat + floor tidak valid)
- Langkah: `1` -> `1` -> `T01` -> `X` -> `X` -> `99` -> `9`
- Expected: `  [ERROR] Data team tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: `T01` + nama kosong -> INS_DATA_TIDAK_VALID, urutan cek setara)
- Catatan: membuktikan urutan cek (validitas menang atas duplikat). Sama dengan TC-P1-25.

**TC-P1-17** · Spec a (ID kosong)
- Langkah: `1` -> `1` -> `(Enter)` -> `Tanpa ID` -> `Freeze` -> `12` -> `8`
- Expected: `  [ERROR] Data team tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: ID kosong)
- Catatan:

**TC-P1-18** · Spec a (floor 13, di atas batas)
- Langkah: `1` -> `1` -> `T06` -> `Taser Test` -> `Taser` -> `13` -> `8`
- Expected: `  [ERROR] Data team tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: floor 13)
- Catatan: T06 tidak boleh masuk list.

**TC-P1-19** · Spec a (floor 0 dan -1, di bawah batas)
- Langkah A: `1` -> `1` -> `T06` -> `Taser Test` -> `Taser` -> `0` -> `8`
- Langkah B: `1` -> `1` -> `T06` -> `Taser Test` -> `Taser` -> `-1` -> `8`
- Expected A dan B: `  [ERROR] Data team tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: floor 0) + Terverifikasi: tubes.exe (input skrip; floor 0 -> pesan ini); sisa: `-1` Belum (uji manual)
- Catatan: floor valid 1..12 (team.cpp:54). Floor 0 sekarang ditolak.

**TC-P1-20** · Spec a (rating 10.5 dan -0.1)
- Langkah A: `1` -> `1` -> `T06` -> `Taser Test` -> `Taser` -> `12` -> `10.5`
- Langkah B: `1` -> `1` -> `T06` -> `Taser Test` -> `Taser` -> `12` -> `-0.1`
- Expected A dan B: `  [ERROR] Data team tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: rating -0.1, 10.1, NaN)
- Catatan:

**TC-P1-21** · Spec a (huruf saat diminta angka + batas bawah floor 1 + batas atas rating 10.0, sukses)
- Langkah: `1` -> `1` -> `T06` -> `Taser Test` -> `Taser` -> `dua belas` -> `1` -> `abc` -> `10.0`
- Expected:
  - setelah `dua belas`: `  [ERROR] Input harus bilangan bulat.` lalu prompt `  Target Floor (1..12): ` lagi
  - setelah `abc`: `  [ERROR] Input harus angka, desimal pakai titik (contoh 8.5).` lalu prompt `  Rating (0.0..10.0): ` lagi
  - akhir: `  [OK] team berhasil ditambahkan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: batas floor 1 dan rating 10.0 diterima); sisa: pesan input `dua belas`/`abc` Belum (uji manual)
- Catatan: floor 1 dan rating 10.0 adalah batas valid (inklusif).

**TC-P1-22** · Spec a + j (insert last, list bertambah satu)
- Langkah: `1` -> `4`
- Expected: 6 baris; baris terakhir persis:
```
6   T06     Taser Test            Taser         1      10.0    0/4
```
  Baris 1–5 sama dengan TC-P1-03.
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: insert last, input ditolak tidak menambah node)
- Catatan: tidak ada baris tambahan dari TC-P1-15 s.d. 20 (semua yang ditolak tidak teralokasi).

**TC-P1-23** · Spec a (insert ulang T06) + g
- Langkah A: `1` -> `1` -> `T06` -> `Lagi` -> `Taser` -> `5` -> `5`
- Langkah B: `1` -> `3` -> `T06`
- Expected A: `  [ERROR] ID team sudah dipakai.`
- Expected B: `  Ditemukan: T06 | Taser Test | Taser | Floor 1 | Rating 10.0 | Anggota 0/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: duplikat); sisa: B Belum (uji manual)
- Catatan: data A valid, jadi pesan yang muncul adalah duplikat.

### Grup b — Insert karakter

Catatan urutan cek `insertKarakter` (karakter.cpp:63-70): data tidak valid dicek **dulu**, baru ID duplikat (sama dengan insertTeam).

**TC-P1-24** · Spec b (ID duplikat C03, data valid)
- Langkah: `2` -> `1` -> `C03` -> `Xingqiu` -> `2` -> `2` -> `4`
- Expected: `  [ERROR] ID karakter sudah dipakai.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: C01 duplikat, setara)
- Catatan:

**TC-P1-25** · Spec b (ID duplikat + rarity tidak valid)
- Langkah: `2` -> `1` -> `C03` -> `Xingqiu` -> `2` -> `2` -> `3`
- Expected: `  [ERROR] Data karakter tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: `C01` + nama kosong, urutan cek setara)
- Catatan: membuktikan urutan cek (validitas menang). Sama dengan TC-P1-16.

**TC-P1-26** · Spec b (ID kosong)
- Langkah: `2` -> `1` -> `(Enter)` -> `Tanpa ID` -> `1` -> `1` -> `4`
- Expected: `  [ERROR] Data karakter tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: ID kosong)
- Catatan:

**TC-P1-27** · Spec b (nama kosong)
- Langkah: `2` -> `1` -> `C20` -> `(Enter)` -> `1` -> `1` -> `4`
- Expected: `  [ERROR] Data karakter tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: nama kosong)
- Catatan:

**TC-P1-28** · Spec b (rarity 3 dan 6)
- Langkah A: `2` -> `1` -> `C20` -> `Amber` -> `1` -> `2` -> `3`
- Langkah B: `2` -> `1` -> `C20` -> `Amber` -> `1` -> `2` -> `6`
- Expected A dan B: `  [ERROR] Data karakter tidak valid.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: rarity 3 dan 6)
- Catatan: C20 tidak boleh muncul di k.

**TC-P1-29** · Spec b (elemen/role tidak valid + huruf, lalu sukses C19 Kirara)
- Langkah: `2` -> `1` -> `C19` -> `Kirara` -> `8` -> `0` -> `abc` -> `7` -> `5` -> `3` -> `empat` -> `4`
- Expected:
  - setelah `8` dan `0` (elemen): `  [ERROR] Pilihan 1..7.` lalu `  Pilih > ` lagi
  - setelah `abc`: `  [ERROR] Input harus bilangan bulat.` lalu `  Pilih > ` lagi
  - `7` = Dendro diterima, daftar Role tampil
  - setelah `5` (role): `  [ERROR] Pilihan 1..4.`
  - `3` = Support diterima
  - setelah `empat`: `  [ERROR] Input harus bilangan bulat.` lalu `  Rarity (4/5): ` lagi
  - akhir: `  [OK] karakter berhasil ditambahkan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: insert C19 Kirara Dendro/Support/4 OK); sisa: pesan `pilihOpsi`/`bacaInt` Belum (uji manual)
- Catatan: elemen/role string tidak valid tidak bisa diketik bebas lewat menu (pilihOpsi). Validasi `isElemenValid`/`isRoleValid` (`Api`, `pyro`, `Tank`) kini dicakup testInsertKarakter.

**TC-P1-30** · Spec b (insert ulang C19) + h
- Langkah A: `2` -> `1` -> `C19` -> `Kirara` -> `7` -> `3` -> `4`
- Langkah B: `2` -> `3` -> `C19`
- Expected A: `  [ERROR] ID karakter sudah dipakai.`
- Expected B: `  Ditemukan: C19 | Kirara | Dendro | Support | 4*`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: duplikat ID); sisa: B Belum (uji manual)
- Catatan:

**TC-P1-31** · Spec b + k (insert last)
- Langkah: `2` -> `4`
- Expected: 19 baris. Baris 1–18 sama dengan TC-P1-04. Baris terakhir:
```
19  C19     Kirara              Dendro    Support   4*
```
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertKarakter: C19 di posisi terakhir, next == nullptr)
- Catatan: tidak ada C20 atau baris tanpa ID.

### Grup i — Find relasi

**TC-P1-32** · Spec i (anggota)
- Langkah: `3` -> `3` -> `T01` -> `C03`
- Expected: `  [YA] Xingqiu adalah anggota National.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: findRelasi(T01, C03))
- Catatan:

**TC-P1-33** · Spec i (bukan anggota)
- Langkah: `3` -> `3` -> `T03` -> `C03`
- Expected: `  [TIDAK] Xingqiu bukan anggota Freeze Ayaka.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testFind: findRelasi(T05, C03) == nullptr, setara)
- Catatan:

**TC-P1-34** · Spec i (team kosong 0/4)
- Langkah: `3` -> `3` -> `T06` -> `C01`
- Expected: `  [TIDAK] Xiangling bukan anggota Taser Test.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: T01 dikosongkan lalu insertRelasi memanggil findRelasi pada team kosong)
- Catatan: findRelasi pada `firstRelasi == nullptr`.

**TC-P1-35** · Spec i (team tidak ada)
- Langkah: `3` -> `3` -> `T99` -> `C03`
- Expected: `  [ERROR] Team tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: cabang pesan ada di main.cpp:282-289, tidak dicakup assert.

**TC-P1-36** · Spec i (karakter tidak ada / case)
- Langkah A: `3` -> `3` -> `T01` -> `C99`
- Langkah B: `3` -> `3` -> `T01` -> `c03`
- Expected A dan B: `  [ERROR] Karakter tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan:

**TC-P1-37** · Spec i (keduanya tidak ada)
- Langkah: `3` -> `3` -> `T99` -> `C99`
- Expected: `  [ERROR] Team tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: team dicek lebih dulu (main.cpp:284).

### Grup c — Insert relasi

Catatan urutan cek `insertRelasi` (team.cpp:191-209): team ada -> karakter ada -> duplikat -> penuh. Jadi karakter yang sudah ada di team penuh dilaporkan **duplikat**, bukan penuh.

**TC-P1-38** · Spec c (team penuh 4/4)
- Langkah A: `3` -> `1` -> `T01` -> `C16`
- Langkah B: `1` -> `3` -> `T01`
- Expected A: `  [ERROR] Team penuh (4/4).`
- Expected B: `... | Anggota 4/4` (jumlah tetap 4)
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T01 + C16 -> REL_TEAM_PENUH, count tetap 4)
- Catatan:

**TC-P1-39** · Spec c (duplikat di team penuh)
- Langkah: `3` -> `1` -> `T01` -> `C03`
- Expected: `  [ERROR] Karakter sudah ada di team ini.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T01 + C01 -> REL_DUPLIKAT)
- Catatan: duplikat menang atas penuh.

**TC-P1-40** · Spec c (karakter duplikat C03 ke T02)
- Langkah: `3` -> `1` -> `T02` -> `C03`
- Expected: `  [ERROR] Karakter sudah ada di team ini.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T02 + C03)
- Catatan:

**TC-P1-41** · Spec c (team tidak ada)
- Langkah: `3` -> `1` -> `T99` -> `C16`
- Expected: `  [ERROR] Team tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T99)
- Catatan:

**TC-P1-42** · Spec c (karakter tidak ada)
- Langkah: `3` -> `1` -> `T05` -> `C99`
- Expected: `  [ERROR] Karakter tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T05 + C99)
- Catatan: T05 tetap 3/4 (dicek di TC-P1-44).

**TC-P1-43** · Spec c (keduanya tidak ada)
- Langkah: `3` -> `1` -> `T99` -> `C99`
- Expected: `  [ERROR] Team tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testListKosong: insertRelasi dengan team dan karakter sama-sama tidak ada -> REL_TEAM_TIDAK_ADA)
- Catatan:

**TC-P1-44** · Spec c (Gorou ke T05: 3/4 -> 4/4)
- Langkah A: `1` -> `3` -> `T05` (cek sebelum)
- Langkah B: `3` -> `1` -> `T05` -> `C18`
- Langkah C: `1` -> `3` -> `T05`
- Langkah D: `3` -> `3` -> `T05` -> `C18`
- Expected A: `... | Anggota 3/4`
- Expected B: `  [OK] Berhasil.`
- Expected C: `  Ditemukan: T05 | Mono Geo | Mono Geo | Floor 11 | Rating 8.0 | Anggota 4/4`
- Expected D: `  [YA] Gorou adalah anggota Mono Geo.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T05 + C18, urutan `C14,C13,C15,C18`)
- Catatan:

**TC-P1-45** · Spec c (insert ke-5 ke T05)
- Langkah: `3` -> `1` -> `T05` -> `C16`
- Expected: `  [ERROR] Team penuh (4/4).`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertRelasi: T05 + C16 -> REL_TEAM_PENUH)
- Catatan: cek ulang `1` -> `3` -> `T05` tetap `Anggota 4/4`.

**TC-P1-46** · Spec c (team kosong 0/4 -> 1/4)
- Langkah A: `3` -> `1` -> `T06` -> `C16`
- Langkah B: `1` -> `3` -> `T06`
- Expected A: `  [OK] Berhasil.`
- Expected B: `  Ditemukan: T06 | Taser Test | Taser | Floor 1 | Rating 10.0 | Anggota 1/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: T01 kosong diisi C01, urutan `C01`)
- Catatan: menguji insertLastRelasi cabang `firstRelasi == nullptr`.

### Grup f — Delete relasi

**TC-P1-47** · Spec f (posisi FIRST: C01 dari T01)
- Langkah A: `3` -> `2` -> `T01` -> `C01`
- Langkah B: `1` -> `3` -> `T01`
- Langkah C: `3` -> `3` -> `T01` -> `C01`
- Langkah D: `2` -> `3` -> `C01`
- Expected A: `  [OK] Berhasil.`
- Expected B: `... | Anggota 3/4`
- Expected C: `  [TIDAK] Xiangling bukan anggota National.`
- Expected D: `  Ditemukan: C01 | Xiangling | Pyro | Sub DPS | 4*` (karakter tetap ada)
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: FIRST, head pindah ke C02)
- Catatan: cabang `prev == nullptr` (karakter.cpp:109-111).

**TC-P1-48** · Spec f (posisi TENGAH: C03 dari T02) + karakter tetap di team lain
- Langkah A: `3` -> `2` -> `T02` -> `C03`
- Langkah B: `3` -> `3` -> `T02` -> `C03`
- Langkah C: `3` -> `3` -> `T01` -> `C03`
- Langkah D: `3` -> `3` -> `T04` -> `C03`
- Langkah E: `1` -> `3` -> `T02`
- Expected A: `  [OK] Berhasil.`
- Expected B: `  [TIDAK] Xingqiu bukan anggota Hyperbloom.`
- Expected C: `  [YA] Xingqiu adalah anggota National.`
- Expected D: `  [YA] Xingqiu adalah anggota Hu Tao Double Hydro.`
- Expected E: `... | Anggota 3/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: TENGAH, urutan `C05,C06,C07`, C03 masih di T01/T04)
- Catatan: C03 ada di slot 3 dari 4 di T02. Relasi C03 di T01/T04 tidak ikut terhapus.

**TC-P1-49** · Spec f (posisi LAST: C13 dari T04)
- Langkah A: `3` -> `2` -> `T04` -> `C13`
- Langkah B: `1` -> `3` -> `T04`
- Langkah C: `3` -> `3` -> `T04` -> `C13`
- Langkah D: `3` -> `3` -> `T05` -> `C13`
- Expected A: `  [OK] Berhasil.`
- Expected B: `... | Anggota 3/4`
- Expected C: `  [TIDAK] Zhongli bukan anggota Hu Tao Double Hydro.`
- Expected D: `  [YA] Zhongli adalah anggota Mono Geo.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: LAST, ekor baru C07, Zhongli masih di T05)
- Catatan: `prev->next = nullptr`, prev jadi ekor baru.

**TC-P1-50** · Spec f (SATU-SATUNYA anggota: C16 dari T06)
- Langkah A: `3` -> `2` -> `T06` -> `C16`
- Langkah B: `1` -> `3` -> `T06`
- Langkah C: `3` -> `3` -> `T06` -> `C16`
- Expected A: `  [OK] Berhasil.`
- Expected B: `... | Anggota 0/4`
- Expected C: `  [TIDAK] Fischl bukan anggota Taser Test.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: T01 dikosongkan, `firstRelasi == nullptr`, count 0)
- Catatan: `firstRelasi` harus kembali `nullptr`.

**TC-P1-51** · Spec f (hapus ulang yang sudah dihapus)
- Langkah A: `3` -> `2` -> `T06` -> `C16`
- Langkah B: `3` -> `2` -> `T02` -> `C03`
- Expected A dan B: `  [ERROR] Karakter bukan anggota team ini.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: hapus ulang T01 + C01 -> REL_BUKAN_ANGGOTA); sisa: A (team kosong) Belum (uji manual)
- Catatan: A = team kosong; B = team berisi 3. Tidak crash, tidak double free.

**TC-P1-52** · Spec f (bukan anggota di team penuh)
- Langkah: `3` -> `2` -> `T03` -> `C16`
- Expected: `  [ERROR] Karakter bukan anggota team ini.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: T01 + C16 saat T01 4/4, setara)
- Catatan: T03 tetap 4/4.

**TC-P1-53** · Spec f (team/karakter tidak ada)
- Langkah A: `3` -> `2` -> `T99` -> `C01`
- Langkah B: `3` -> `2` -> `T01` -> `C99`
- Langkah C: `3` -> `2` -> `T01` -> `c02`
- Expected A: `  [ERROR] Team tidak ditemukan.`
- Expected B dan C: `  [ERROR] Karakter tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: T99, C99); sisa: C (`c02`) Belum (uji manual)
- Catatan: C02 tetap anggota T01 (cek `3` -> `3` -> `T01` -> `C02` -> `  [YA] Bennett adalah anggota National.`).

**TC-P1-54** · Spec f + k (karakter tidak ikut terhapus)
- Langkah: `2` -> `4`
- Expected: tabel 19 baris persis sama dengan TC-P1-31 (C01, C03, C13, C16 masih ada).
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: jumlah karakter tetap, C01/C03 masih ada)
- Catatan: delete relasi hanya membebaskan node relasi.

**TC-P1-55** · Spec f + j (ringkasan jumlah)
- Langkah: `1` -> `4`
- Expected (persis):
```
No  ID      Nama Team             Archetype     Floor  Rating  Anggota
----------------------------------------------------------------------
1   T01     National              National      12     9.0     3/4
2   T02     Hyperbloom            Hyperbloom    12     9.5     3/4
3   T03     Freeze Ayaka          Freeze        12     9.2     4/4
4   T04     Hu Tao Double Hydro   Vaporize      12     9.3     3/4
5   T05     Mono Geo              Mono Geo      11     8.0     4/4
6   T06     Taser Test            Taser         1      10.0    0/4
```
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: tabel setelah modifikasi tidak di-assert (testShow hanya pada dummy murni).

### Grup c lanjutan — Isi ulang slot yang dikosongkan

**TC-P1-56** · Spec c (C19 Kirara ke T01 yang dikosongkan satu slot, lalu penuh lagi)
- Langkah A: `3` -> `1` -> `T01` -> `C19`
- Langkah B: `1` -> `3` -> `T01`
- Langkah C: `3` -> `3` -> `T01` -> `C19`
- Langkah D: `3` -> `1` -> `T01` -> `C01`
- Expected A: `  [OK] Berhasil.`
- Expected B: `... | Anggota 4/4`
- Expected C: `  [YA] Kirara adalah anggota National.`
- Expected D: `  [ERROR] Team penuh (4/4).`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: C19 mengisi slot kosong T02, urutan `C05,C06,C07,C19`)
- Catatan: urutan slot T01 sekarang C02, C03, C04, C19. Urutan slot setelah delete/insert kini dicek lewat `urutanAnggota` di test_main (tampilan menu baru ada di P2 via spec l).

**TC-P1-57** · Spec c (masukkan kembali ke team yang tadi dihapus tengah)
- Langkah A: `3` -> `1` -> `T02` -> `C03`
- Langkah B: `3` -> `3` -> `T02` -> `C03`
- Expected A: `  [OK] Berhasil.`
- Expected B: `  [YA] Xingqiu adalah anggota Hyperbloom.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: C01 dimasukkan kembali ke T01 setelah dihapus, setara)
- Catatan: T02 kembali 4/4; Xingqiu kini di slot 4.

**TC-P1-58** · Spec c (team yang pernah dikosongkan total bisa diisi lagi)
- Langkah A: `3` -> `1` -> `T06` -> `C16`
- Langkah B: `1` -> `3` -> `T06`
- Expected A: `  [OK] Berhasil.`
- Expected B: `... | Anggota 1/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testDeleteRelasi: T01 kosong total diisi lagi, urutan `C01`)
- Catatan: membuktikan `firstRelasi` bersih setelah TC-P1-50.

### Grup exit — Dealokasi

**TC-P1-59** · Keluar program (state sudah dimodifikasi)
- Precondition: Main Menu, setelah TC-P1-58.
- Langkah: `0`
- Expected: `Semua memori dibebaskan. Sampai jumpa!` lalu program selesai normal. Di PowerShell `echo $LASTEXITCODE` -> `0`.
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (main: destroyListTeam + destroyListKarakter setelah modifikasi, kedua `first == nullptr`); sisa: pesan dan exit code lewat `0` Belum (uji manual)
- Catatan: urutan di kode: `destroyListTeam` (main.cpp:351) lalu `destroyListKarakter` (main.cpp:352). Tidak boleh ada dialog crash Windows atau exit code selain 0.

---

## SESI 2 (restart program: data dummy bersih)

**TC-P1-60** · Keluar langsung dengan data dummy penuh
- Precondition: program baru dijalankan.
- Langkah: `0`
- Expected: `Semua memori dibebaskan. Sampai jumpa!`, exit code `0`.
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: menguji destroy pada 5 team / 19 relasi / 18 karakter tanpa modifikasi. Jalur destroy yang sama sudah lewat TC-P1-65 (EOF), tetapi keluar lewat `0` belum dicoba. **Restart** program untuk TC berikutnya.

**TC-P1-61** · Input angka di luar range int (floor)
- Precondition: program baru dijalankan.
- Langkah: `1` -> `1` -> `T07` -> `Overflow` -> `Test` -> `99999999999` -> `5` -> `5`
- Expected: setelah `99999999999`: `  [ERROR] Input harus bilangan bulat.` lalu prompt `  Target Floor (1..12): ` lagi. Akhir: `  [OK] team berhasil ditambahkan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: overflow membuat `istringstream >> int` gagal, ditangani seperti huruf.

**TC-P1-62** · Input angka campur huruf/desimal ditolak utuh
- Precondition: lanjut dari TC-P1-61.
- Langkah A: `1` -> `1` -> `T08` -> `Campur` -> `Test` -> `12abc` -> `4.5` -> `12` -> `9,5` -> `9.5abc` -> `9.5`
- Langkah B: `1` -> `3` -> `T08`
- Langkah C: `2` -> `1` -> `C20` -> `Amber` -> `1` -> `2` -> `4.5` -> `4`
- Langkah D: `2` -> `3` -> `C20`
- Expected:
  - A: setelah `12abc` dan `4.5`: masing-masing `  [ERROR] Input harus bilangan bulat.` lalu prompt floor lagi; setelah `9,5` dan `9.5abc`: masing-masing `  [ERROR] Input harus angka, desimal pakai titik (contoh 8.5).` lalu prompt rating lagi; akhir `  [OK] team berhasil ditambahkan.`
  - B: `  Ditemukan: T08 | Campur | Test | Floor 12 | Rating 9.5 | Anggota 0/4`
  - C: setelah `4.5`: `  [ERROR] Input harus bilangan bulat.` lalu `  Rarity (4/5): ` lagi; akhir `  [OK] karakter berhasil ditambahkan.`
  - D: `  Ditemukan: C20 | Amber | Pyro | Sub DPS | 4*`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: tubes.exe (input skrip) untuk A (floor `12abc`/`4.5` ditolak, rating `9,5`/`9.5abc` ditolak, `9.5` diterima); sisa: B, C, D Belum (uji manual)
- Catatan: dulu Temuan B3 (sisa input dibuang diam-diam). Sudah diperbaiki: seluruh baris harus satu angka.

**TC-P1-63** · Spasi di ID di-trim
- Precondition: lanjut sesi 2.
- Langkah A: `1` -> `1` -> ` T01 ` (spasi depan dan belakang) -> `Spasi` -> `Test` -> `1` -> `1`
- Langkah B: `1` -> `3` -> ` T01 `
- Langkah C: `1` -> `1` -> `  T09  ` -> `Tes Team` -> `Tes` -> `12` -> `9.5`
- Langkah D: `1` -> `3` -> `T09`
- Expected:
  - A: `  [ERROR] ID team sudah dipakai.`
  - B: `  Ditemukan: T01 | National | National | Floor 12 | Rating 9.0 | Anggota 4/4`
  - C: `  [OK] team berhasil ditambahkan.`
  - D: `  Ditemukan: T09 | Tes Team | Tes | Floor 12 | Rating 9.5 | Anggota 0/4`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: tubes.exe (input skrip)
- Catatan: dulu Temuan B4. Sudah diperbaiki: `bacaBaris` men-trim semua input. Tabel j tidak boleh menampilkan dua T01.

**TC-P1-64** · Nama/archetype team kosong ditolak
- Precondition: lanjut sesi 2.
- Langkah A: `1` -> `1` -> `T10` -> `(Enter)` -> `(Enter)` -> `5` -> `5`
- Langkah B: `1` -> `1` -> `T10` -> `Nama Ada` -> `(Enter)` -> `5` -> `5`
- Langkah C: `1` -> `3` -> `T10`
- Expected A dan B: `  [ERROR] Data team tidak valid.`
- Expected C: `  [ERROR] Team T10 tidak ditemukan.`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: test_main.exe (testInsertTeam: nama kosong dan archetype kosong -> INS_DATA_TIDAK_VALID)
- Catatan: dulu Temuan B2. Sudah diperbaiki di team.cpp:69.

**TC-P1-65** · EOF di Main Menu
- Precondition: **restart** program.
- Langkah: tekan `Ctrl+Z` lalu Enter di `Pilih menu > ` (atau jalankan dengan input berpipa yang kosong).
- Expected: `  [INFO] Input berakhir (EOF). Program ditutup.` lalu `Semua memori dibebaskan. Sampai jumpa!`, exit code `0`.
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: tubes.exe (input skrip)
- Catatan: `bacaInt` mengembalikan 0 saat EOF, main loop berhenti, destroy jalan.

**TC-P1-66** · EOF di pilihan Elemen
- Precondition: **restart** program.
- Langkah: `2` -> `1` -> `C20` -> `Amber` -> `Ctrl+Z` lalu Enter di `  Pilih > `.
- Expected:
  - `  [INFO] Input berakhir (EOF). Program ditutup.` tercetak **sekali**
  - **tidak ada** `  [ERROR] Pilihan 1..7.` berulang (tidak loop)
  - **tidak ada** `  [OK] karakter berhasil ditambahkan.` (form terpotong tidak di-insert)
  - judul/daftar Role dan banner Main Menu boleh tercetak sekali lagi tanpa menunggu input (pembaca langsung kembali karena `g_inputHabis`)
  - akhir: `Semua memori dibebaskan. Sampai jumpa!`, exit code `0`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Terverifikasi: tubes.exe (input skrip)
- Catatan: dulu Temuan B1 (loop tak berujung). Sudah diperbaiki: `pilihOpsi` berhenti saat `g_inputHabis` (main.cpp:87, 91), form dibatalkan (main.cpp:239). Input redirect (`tubes.exe < input.txt`) yang habis di tengah form kini aman.

**TC-P1-67** · Akses menu spec di luar P1 tidak crash
- Precondition: **restart** program.
- Langkah: `1` -> `2` -> `(Enter)` -> `0` -> `2` -> `2` -> `(Enter)` -> `0` -> `3` -> `4` -> `(Enter)` -> `5` -> `(Enter)` -> `0` -> `4` -> `1` -> `(Enter)` -> `0` -> `0`
- Expected: berturut-turut `  [INFO] Spec d belum tersedia (dikerjakan di Progress 2).`, `  [INFO] Spec e belum tersedia (dikerjakan di Progress 2).`, `  [INFO] Spec l belum tersedia (dikerjakan di Progress 2).`, `  [INFO] Spec s belum tersedia (dikerjakan di Progress 3).`, `  [INFO] Spec m belum tersedia (dikerjakan di Progress 2).`, lalu `Semua memori dibebaskan. Sampai jumpa!`.
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: memastikan menu P2/P3 aman ditekan saat demo P1.

**TC-P1-68** · Pilihan di luar range pada submenu lain
- Precondition: lanjut sesi 2 (Main Menu).
- Langkah A: `2` -> `9` -> `(Enter)` -> `0`
- Langkah B: `3` -> `6` -> `(Enter)` -> `0`
- Langkah C: `4` -> `7` -> `(Enter)` -> `0`
- Expected A: `  [ERROR] Pilihan tidak tersedia (0..4).`
- Expected B: `  [ERROR] Pilihan tidak tersedia (0..5).`
- Expected C: `  [ERROR] Pilihan tidak tersedia (0..6).`
- Hasil: [ ] Pass  [ ] Fail
- Verifikasi: Belum (uji manual)
- Catatan: dulu N2 (submenu diam saja). Sudah diperbaiki lewat `pilihanTidakAda` (main.cpp:95-97).

### Cakupan yang tidak bisa diuji lewat menu P1 (kini dicakup test_main.exe)

- List kosong (`Belum ada team.` / `Belum ada karakter.`, find/insertRelasi/deleteRelasi/destroy pada list kosong): **Terverifikasi: test_main.exe (testListKosong)**.
- Elemen/role string tidak valid ke `insertKarakter` (`Api`, `pyro`, `Tank`): **Terverifikasi: test_main.exe (testInsertKarakter)**.
- Urutan slot setelah delete/insert (`urutanAnggota`: `C01,C02,C03,C04`, `C14,C13,C15,C18`, `C02,C03,C04`, `C05,C06,C07`, `C12,C03,C07`, `C05,C06,C07,C19`): **Terverifikasi: test_main.exe (testInsertRelasi, testDeleteRelasi)**. Tampilan lewat menu tetap menunggu spec l (P2).
- Rating NaN ditolak: **Terverifikasi: test_main.exe (testInsertTeam)**.

---

## Smoke test 2 menit untuk demo

Jalankan pada program yang baru di-restart. Semua harus sesuai sebelum demo.

| # | Langkah | Expected kunci | Hasil |
|---|---|---|---|
| 1 | `1` -> `4` | Tabel 5 team, T01–T04 `4/4`, T05 `3/4` | [ ] |
| 2 | `3` -> `1` -> `T05` -> `C18` lalu `3` -> `1` -> `T05` -> `C16` | `  [OK] Berhasil.` lalu `  [ERROR] Team penuh (4/4).` | [ ] |
| 3 | `3` -> `1` -> `T02` -> `C03` | `  [ERROR] Karakter sudah ada di team ini.` | [ ] |
| 4 | `3` -> `2` -> `T02` -> `C03` lalu `3` -> `3` -> `T02` -> `C03` lalu `3` -> `3` -> `T01` -> `C03` | `  [OK] Berhasil.`, `  [TIDAK] Xingqiu bukan anggota Hyperbloom.`, `  [YA] Xingqiu adalah anggota National.` | [ ] |
| 5 | `2` -> `1` -> `C19` -> `Kirara` -> `7` -> `3` -> `4` lalu `3` -> `1` -> `T02` -> `C19` | `  [OK] karakter berhasil ditambahkan.` lalu `  [OK] Berhasil.` | [ ] |
| 6 | `2` -> `4` lalu `1` -> `4` | 19 karakter (C19 terakhir); T02 `4/4`, T05 `4/4` | [ ] |
| 7 | `0` di Main Menu | `Semua memori dibebaskan. Sampai jumpa!`, tidak crash | [ ] |

Ingat: tiap langkah diakhiri `(Enter)` untuk `Tekan Enter untuk lanjut...` dan `0` kembali ke Main Menu.

---

## Cek memori (Dr. Memory)

### Build khusus

```
g++ -std=c++11 -g -gdwarf-2 -fno-inline -static-libgcc -static-libstdc++ -o tubes.exe src/main.cpp src/team.cpp src/karakter.cpp
```

`-gdwarf-2` dibutuhkan supaya Dr. Memory bisa membaca simbol MinGW dan menunjuk file:line. Dr. Memory paling stabil untuk binary 32-bit. Bila hasil 64-bit aneh (banyak error di DLL sistem), build ulang dengan toolchain MinGW i686 atau `-m32`.

### Jalankan

Interaktif:

```
drmemory -- tubes.exe
```

Dengan log di folder tetap (buat foldernya dulu):

```
mkdir drmem-log
drmemory -logdir drmem-log -- tubes.exe
```

Skenario minimal yang dijalankan di bawah Dr. Memory, dalam satu run:
1. Smoke test langkah 1–6 di atas (insert, penuh, duplikat, delete relasi tengah, insert karakter, insert relasi).
2. TC-P1-47, 49, 50 (delete first, last, satu-satunya).
3. Insert yang ditolak: TC-P1-15, 18, 25, 38 (membuktikan tidak ada alokasi saat ditolak).
4. Keluar dengan `0` (bukan menutup jendela atau `Ctrl+C`; kalau tidak, destroy tidak jalan dan leak palsu muncul).

Input redirect yang berakhir EOF di tengah form sekarang aman (B1 sudah diperbaiki): program keluar lewat destroy, jadi run otomatis `drmemory -- tubes.exe < input.txt` juga valid.

Test driver juga bisa dijalankan di bawah Dr. Memory: `drmemory -- test_main.exe` (build test dengan `-g -gdwarf-2`).

### Kriteria lulus

Di ringkasan akhir (`results.txt` di folder log, juga dicetak ke konsol):

```
ERRORS FOUND:
      0 unique,     0 total unaddressable access(es)
      0 unique,     0 total uninitialized access(es)
      0 unique,     0 total invalid heap argument(s)
      ...
      0 unique,     0 total,      0 byte(s) of leak(s)
      0 unique,     0 total,      0 byte(s) of possible leak(s)
```

- **Wajib 0**: unaddressable access, invalid heap argument, leak. Satu saja dengan callstack di `src/team.cpp`, `src/karakter.cpp`, atau `src/main.cpp` = FAIL, catat file:line dan laporkan ke PIC (team.cpp -> Abdullah, karakter.cpp -> Dika, main.cpp -> bersama).
- **Boleh diabaikan** hanya jika seluruh callstack berada di runtime MinGW/CRT/`ntdll` (tidak ada frame `src/`). Catat sebagai noise toolchain.
- `possible leak` dengan frame `src/` tetap diselidiki.

| Cek | Hasil | Catatan (perintah persis, versi Dr. Memory) |
|---|---|---|
| Run Dr. Memory skenario di atas | [ ] Pass [ ] Fail | |

Alternatif bila Dr. Memory tidak jalan: WSL + valgrind.

```
g++ -std=c++11 -g -O0 -o tubes src/main.cpp src/team.cpp src/karakter.cpp
valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./tubes
```

Lulus: `All heap blocks were freed -- no leaks are possible` dan `ERROR SUMMARY: 0 errors from 0 contexts`.

---

## Temuan saat menyusun checklist

Status per 3 Des 2026, setelah fix B1–B4. Bukti: build 0 error 0 warning, `test_main.exe` 111 assert lulus, uji input berpipa ke `tubes.exe` (lihat penanda per TC).

### Bug (perilaku salah)

| ID | Lokasi fix | Temuan awal | Status | TC bukti | PIC |
|---|---|---|---|---|---|
| B1 | `src/main.cpp:20-45`, `83-93`, `194`, `239` | EOF membuat `pilihOpsi` loop tak berujung mencetak `  [ERROR] Pilihan 1..7.` | **Sudah diperbaiki**: flag `g_inputHabis`, pesan `  [INFO] Input berakhir (EOF). Program ditutup.`, form terpotong tidak di-insert, keluar lewat destroy dengan exit 0. | TC-P1-65, 66 (tubes.exe) | bersama (main.cpp) |
| B2 | `src/team.cpp:69` | `insertTeam` menerima `namaTeam`/`archetype` kosong. | **Sudah diperbaiki**: keduanya kosong -> `INS_DATA_TIDAK_VALID`. | TC-P1-64 (test_main.exe) | Abdullah |
| B3 | `src/main.cpp:49-72` | `cin >> x` membaca awalan angka dan membuang sisa (`4.5` -> 4, `12abc` -> 12, `9,5` -> 9). | **Sudah diperbaiki**: seluruh baris harus satu angka; ditolak dengan `  [ERROR] Input harus bilangan bulat.` / `  [ERROR] Input harus angka, desimal pakai titik (contoh 8.5).` | TC-P1-62 (tubes.exe) | bersama (main.cpp) |
| B4 | `src/main.cpp:24-45` | ID tidak di-trim; ` T01` lolos cek duplikat. | **Sudah diperbaiki**: `bacaBaris` men-trim semua input. | TC-P1-63 (tubes.exe) | bersama (main.cpp) |

### Catatan non-bug (gaya/UX/dokumen)

- N1 **Sudah diperbaiki**: Cari team mencetak `Rating 9.0` (`fixed << setprecision(1)`, `src/main.cpp:208`), format cout dipulihkan sesudahnya. Bukti: TC-P1-05 / TC-P1-63 (tubes.exe).
- N2 **Sudah diperbaiki**: pilihan menu/submenu di luar range mencetak `  [ERROR] Pilihan tidak tersedia (0..N).` (`src/main.cpp:95-97`, dipanggil di 216, 256, 295, 318, 346). Bukti: TC-P1-02 (tubes.exe, submenu team `9`); submenu lain TC-P1-68 belum diuji.
- N3 **Sudah diperbaiki**: urutan validasi `insertTeam` (`src/team.cpp:68-75`) kini sama dengan `insertKarakter` (`src/karakter.cpp:63-70`): data tidak valid dulu, baru ID duplikat. Bukti: TC-P1-16 dan TC-P1-25 (test_main.exe).
- N4 **Sudah diperbaiki**: floor valid 1..12 di kode (`src/team.cpp:54`, `src/mll_types.h:69`, prompt `src/main.cpp:192`), cocok dengan `docs/rancangan-awal.md:49`.
- N5 (tetap catatan) `muatDataDummy` (`src/main.cpp:155`, `165`, `176`) mengabaikan nilai balik insert. Data dummy saat ini valid semua (dibuktikan `muatDummy` di test_main.exe yang meng-assert setiap insert `INS_OK`/`REL_OK`), tetapi bila data diubah dan ada yang ditolak, program tidak memberi peringatan.
