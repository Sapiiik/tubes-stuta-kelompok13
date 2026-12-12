# Penjelasan Progress 2 - Lane Andhika (Karakter + query sisi child)

File: `src/karakter.cpp`. Spec yang dibahas: e, o, q, r.

Hal yang mendasari semua spec di sini: node karakter **tidak punya pointer ke team**. Untuk tahu siapa yang memakai suatu karakter, semua team harus ditelusuri. Biayanya O(T x R), dengan T jumlah team dan R paling banyak 4.

Contoh memakai data awal program: C03 Xingqiu dipakai di T01 (slot 3), T02 (slot 3), dan T04 (slot 2).

---

## e. deleteKarakter

**Alur pointer** (hapus `C03`):

1. Cari `C` beserta `prev` di ListKarakter. Hasilnya `prev` = C02, `C` = C03.
2. `hapusRelasiKeKarakter(LT, C)` menelusuri semua team:
   - T01: `R` di slot 3 cocok (`R->child == C`), `prev` = relasi C02, jadi `prev->next` = relasi C04. Node `R` dibebaskan.
   - T02: slot 3 dilepas, relasi C06 tersambung ke relasi C07.
   - T03: tidak ada yang cocok, tidak berubah.
   - T04: slot 2 dilepas, relasi C12 tersambung ke relasi C07.
   - T05: tidak berubah.
3. Sekarang tidak ada `child` yang menunjuk C03. Lepas dari ListKarakter: `prev->next = C->next`, jadi C02 menunjuk C04.
4. `C->next = nullptr`, lalu `deallocateKarakter(C)`.
5. Hasil: T01 3/4, T02 3/4, T04 3/4. Total relasi turun dari 19 menjadi 16.

**Kasus tepi:**

| Kondisi | Yang terjadi |
|---|---|
| ID tidak ada atau list kosong | return `false`, tidak ada relasi yang disentuh |
| Karakter pertama atau satu-satunya | `LK.first = C->next` |
| Karakter terakhir | `prev->next` menjadi nullptr |
| Karakter belum dipakai team (C16, C17, C18) | helper mengembalikan 0, lanjut hapus node |
| Relasinya ada di slot pertama | `P->firstRelasi = berikut` |
| Relasinya satu-satunya di team | `P->firstRelasi` menjadi nullptr, team tetap ada dengan 0/4 |

**Pertanyaan viva:**

1. *Apa yang terjadi kalau node karakter dihapus lebih dulu?* `R->child` di T01, T02, dan T04 masih menyimpan alamat lama (dangling pointer). Begitu team ditampilkan, program membaca memori yang sudah dibebaskan: bisa crash atau menampilkan data acak.
2. *Di helper, kenapa `R->next` disimpan ke `berikut`?* Setelah `delete R`, isi `R` tidak boleh dibaca lagi.
3. *Kenapa `prev` tidak digeser setelah menghapus?* Node sebelum `berikut` masih `prev` yang sama, karena `R` sudah tidak ada. `prev` hanya maju kalau `R` tidak dihapus.
4. *Kenapa tidak memanggil `deleteRelasi` (f) untuk tiap team?* Bisa, tetapi f menerima ID lalu mencari team dan karakter dari awal lagi. Helper ini sudah memegang alamatnya, jadi cukup satu kali jalan.

**Di menu:** jumlah relasi yang ikut terhapus diambil dari `countRelasiKarakter` sebelum konfirmasi y/n. Setelah dihapus, `C` di `main` tidak boleh dipakai lagi, jadi pesan berhasil memakai variabel `id`.

---

## o. showTeamDariKarakter

**Alur pointer** (`C03`):

1. `C = findKarakter(LK, "C03")`. Kalau nullptr, return `false` tanpa mencetak apa pun.
2. `P` berjalan dari `LT.first`. Tiap team dicek dengan `findRelasi(P, C)`.
3. Kalau hasilnya bukan nullptr, team itu dicetak. Untuk C03 yang tercetak T01, T02, T04.

**Kasus tepi:** karakter ada tetapi belum dipakai (C16) mencetak `(belum dipakai team mana pun)`.

**Pertanyaan viva:** *Kenapa return bool?* Supaya `main` bisa membedakan "karakter tidak ada" (pesan error) dengan "karakter ada tetapi belum dipakai" (hasil yang sah).

---

## q. countRelasiKarakter

Alurnya sama dengan o, tetapi hanya menghitung. `C == nullptr` langsung mengembalikan 0.

Contoh: C03 = 3, C13 = 2, C01 = 1, C17 = 0.

**Pertanyaan viva:** *Kenapa cukup `n++` sekali per team?* `insertRelasi` (c) menolak karakter ganda di team yang sama, jadi satu team paling banyak punya satu relasi ke `C`.

---

## r. countKarakterTanpaRelasi dan showKarakterTanpaRelasi

**Alur pointer:**

1. `C` berjalan dari `LK.first` sampai nullptr.
2. Untuk tiap `C`, kalau `countRelasiKarakter(LT, C) == 0` maka dihitung (atau dicetak pada versi show).

Data awal menghasilkan 3: Fischl, Furina, Gorou.

**Contoh perubahan nilai:**

- Keluarkan C01 dari T01: menjadi 4, karena Xiangling hanya dipakai di T01.
- Keluarkan C03 dari T01: tetap 4, karena Xingqiu masih dipakai di T02 dan T04.
- Masukkan C18 ke T05: turun menjadi 3.

**Pertanyaan viva:**

1. *Berapa kompleksitasnya?* O(K x T x R), dengan K jumlah karakter. Untuk 18 karakter, 5 team, dan maksimal 4 relasi, paling banyak sekitar 360 perbandingan.
2. *Kenapa jumlah pemakaian tidak disimpan saja sebagai atribut karakter?* Nilainya harus diubah di setiap insert, delete, dan edit relasi. Kalau satu tempat terlewat, datanya salah. Menghitung langsung dari list selalu benar.

---

## Uji yang sudah dijalankan

Fungsi `testDeleteKarakter` dan `testQueryP2` di `tests/test_main.cpp`: hapus C03 yang dipakai 3 team lalu menampilkan semua team lagi, memastikan semua `child` masih menunjuk node yang ada, hapus karakter pertama, tengah, terakhir, sampai list kosong, serta nilai r sebelum dan sesudah relasi berubah.
