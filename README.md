# Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact

Tugas Besar Struktur Data, Multi Linked List Tipe A.
Program console C++ untuk mengelola data team (parent), karakter (child), dan relasi keduanya. Satu team berisi maksimal 4 karakter, dan satu karakter bisa dipakai di banyak team.

## Kelompok 13 (S1IT-KJ-25-04)

| Nama | NIM | Bagian |
|---|---|---|
| Abdullah Syafiq | 103062500186 | Team dan relasi (`team.h`, `team.cpp`) |
| Andhika Setyo Pratikno | 103062500183 | Karakter (`karakter.h`, `karakter.cpp`) |

Asisten praktikum: Wulang Dhanadipa

## Cara compile dan menjalankan

Butuh `g++` dengan dukungan C++11. Jalankan dari folder utama repo.

```bash
g++ -std=c++11 -Wall -Wextra src/main.cpp src/team.cpp src/karakter.cpp -o tubes
./tubes
```

Menjalankan test:

```bash
g++ -std=c++11 -Wall -Wextra -Isrc tests/test_main.cpp src/team.cpp src/karakter.cpp -o test_main
./test_main
```

Di Command Prompt Windows, jalankan dengan `tubes` dan `test_main` (tanpa `./`).

## Struktur folder `src/`

```
src/
├── mll_types.h     struct team, karakter, relasi, dan list
├── team.h          deklarasi fungsi team dan relasi
├── team.cpp        implementasi fungsi team dan relasi
├── karakter.h      deklarasi fungsi karakter
├── karakter.cpp    implementasi fungsi karakter dan query dari sisi karakter
└── main.cpp        menu console dan data awal
```

Laporan ada di `docs/laporan/`.

## Progres

| Tahap | Spesifikasi | Status |
|---|---|---|
| Progress 1 | a, b, c, f, g, h, i, j, k | Selesai |
| Progress 2 | d, e, l, m, o, q, r | Selesai |
| Progress 3 | n, p, s | Selesai |

Semua 19 spesifikasi (a sampai s) sudah selesai (100%).
