# Penjelasan Progress 2 - Lane Syafiq (Team + Relasi)

File: `src/team.cpp`. Spec yang dibahas: d, l, m.

Contoh memakai data awal program:

- ListTeam: `T01 National` -> `T02 Hyperbloom` -> `T03 Freeze Ayaka` -> `T04 Hu Tao Double Hydro` -> `T05 Mono Geo` -> nullptr
- T01 berisi `R1(child=C01)` -> `R2(child=C02)` -> `R3(child=C03)` -> `R4(child=C04)` -> nullptr

---

## d. deleteTeam

**Alur pointer** (hapus `T03`, posisi tengah):

1. `prev = nullptr`, `P = L.first` (T01). Selama ID belum cocok: `prev = P`, lalu `P = P->next`.
2. Berhenti saat `P` = T03 dan `prev` = T02.
3. `deleteAllRelasi(P)`: simpan `R->next`, `delete R`, pindah ke node yang disimpan, ulangi sampai habis. Akhirnya `P->firstRelasi = nullptr`.
4. `prev != nullptr`, jadi `prev->next = P->next`. T02 sekarang menunjuk T04.
5. `P->next = nullptr`, lalu `deallocateTeam(P)`.
6. Hasil: T01 -> T02 -> T04 -> T05 -> nullptr. Node C08 sampai C11 tetap ada di ListKarakter.

**Kasus tepi:**

| Kondisi | Yang terjadi |
|---|---|
| List kosong atau ID tidak ada | `P` menjadi nullptr, return `false`, tidak ada yang berubah |
| Team pertama | `prev == nullptr`, jadi `L.first = P->next` |
| Satu-satunya team | sama dengan kasus pertama; `P->next` nullptr, jadi `L.first` menjadi nullptr |
| Team terakhir | `prev->next = P->next` bernilai nullptr, jadi `prev` menjadi ekor baru |
| Team tanpa anggota | `deleteAllRelasi` tidak melakukan apa-apa, lanjut hapus team |

**Pertanyaan viva:**

1. *Kenapa relasi dihapus sebelum node team?* Alamat relasi pertama hanya disimpan di `P->firstRelasi`. Kalau `P` di-`delete` dulu, alamat itu hilang dan semua node relasinya bocor (memory leak).
2. *Kenapa karakter tidak ikut terhapus?* Relasi hanya menyimpan alamat karakter. Node karakter milik ListKarakter dan mungkin masih dipakai team lain, misalnya Xingqiu yang ada di T01, T02, dan T04.
3. *Kenapa tidak memakai `findTeam`?* `findTeam` hanya mengembalikan `P`. Pada singly linked list kita juga butuh elemen sebelumnya (`prev`) untuk menyambung list, dan tidak ada pointer mundur.

**Di menu:** `main.cpp` mencari team lewat `findTeam`, menampilkan `countRelasiTeam(P)` sebagai jumlah relasi yang ikut terhapus, lalu meminta y/n. Setelah `deleteTeam` dipanggil, `P` di `main` sudah tidak valid, jadi pesan berhasil memakai variabel `id`, bukan `P->info`.

---

## l. showKarakterDariTeam

**Alur pointer** (`T01`):

1. `P = findTeam(L, "T01")`. Kalau nullptr, return `false` tanpa mencetak apa pun.
2. Cetak judul `[T01] National (4/4)`.
3. `R = P->firstRelasi`. Tiap putaran: `C = R->child`, cetak `C->info`, lalu `R = R->next` sampai nullptr.

**Kasus tepi:** team tanpa anggota mencetak `(belum ada karakter)`. Nomor slot tidak disimpan di node; slot adalah urutan node di list relasi, jadi setelah ada anggota yang dikeluarkan nomornya otomatis rapat lagi.

**Pertanyaan viva:**

1. *Kenapa parameternya tidak perlu ListKarakter?* Data karakter sudah bisa dicapai lewat `R->child`.
2. *Berapa langkahnya?* Mencari team O(T), lalu menelusuri paling banyak 4 relasi.

---

## m. showTeamDanKarakter

**Alur pointer:**

1. List kosong: cetak "Belum ada team." lalu return.
2. Loop luar `P` dari `L.first` sampai nullptr (list team).
3. Untuk tiap `P`, loop dalam `R` dari `P->firstRelasi` sampai nullptr (list relasi milik team itu).

Spec l dan m memakai helper yang sama, yaitu `cetakJudulTeam` dan `cetakAnggotaTeam`, supaya formatnya seragam. Keduanya `static`, artinya hanya dikenal di `team.cpp`.

**Pertanyaan viva:**

1. *Apa beda j dan m?* j hanya menampilkan data team dan jumlah anggotanya. m menampilkan juga isi anggotanya.
2. *Kenapa m lebih mudah daripada n (karakter beserta team)?* Arah pointernya dari team ke karakter. Untuk n harus menelusuri semua team berulang kali karena karakter tidak punya pointer balik.

---

## Uji yang sudah dijalankan

Fungsi `testDeleteTeam` dan `testQueryP2` di `tests/test_main.cpp`: hapus posisi pertama, tengah, terakhir, satu-satunya, team kosong, dan ID yang tidak ada; jumlah karakter tetap 18 setelah team dihapus; urutan slot di l; team kosong di l dan m.
