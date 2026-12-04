# Penjelasan Progress 1 - Lane Dika (Karakter / Child)

File: `src/karakter.cpp`. Spec P1: b, f, h, k (+ primitif, validasi, destroy).

Data dummy yang dipakai di contoh:

```
ListKarakter: C01 Bennett -> C02 Xiangling -> C03 Xingqiu -> C04 Sucrose -> nullptr
ListTeam:     T01 National : [C01, C02, C03, C04]
              T02 Vaporize : [C03, C01, C02]
```

---

## b. insertKarakter

**Alur pointer** (tambah C05 Raiden, Electro, Sub DPS, 5):
1. Validasi: ID tidak kosong, nama tidak kosong, elemen/role/rarity valid. Gagal -> `INS_DATA_TIDAK_VALID`.
2. `findKarakter(L, "C05")` -> nullptr, jadi ID unik. Kalau ketemu -> `INS_ID_DUPLIKAT`.
3. Baru sekarang `allocateKarakter` -> node baru, `next = nullptr`.
4. `insertLastKarakter`: `Q = L.first` (C01), maju sampai `Q->next == nullptr` (C04), lalu `C04->next = C05`.

**Kasus tepi:** list kosong (`L.first = C`), ID duplikat, elemen/role salah eja, rarity selain 4/5. Gagal = tidak ada `new`, list tidak berubah.

**Viva:**
- *Kenapa alokasi di akhir?* Kalau `new` dilakukan sebelum validasi lalu ditolak, node itu bocor (memory leak).
- *Kenapa insert last, bukan first?* Supaya spec k menampilkan urutan sesuai input. Biaya O(n), n kecil.

---

## h. findKarakter

**Alur pointer** (cari "C03"): `C = L.first` (C01) -> beda -> C02 -> beda -> C03 -> sama, return alamat C03.

**Kasus tepi:** list kosong -> loop tidak jalan, return nullptr. ID tidak ada -> C sampai nullptr, return nullptr.

**Viva:**
- *Kenapa return alamat, bukan bool?* Pemanggil (spec c, f, s milik Abdullah) butuh alamat untuk disimpan di `R->child` atau dibandingkan dengan `R->child`.
- *Kompleksitas?* O(n), sequential search karena linked list tidak bisa random access.

---

## f. deleteRelasi (keluarkan karakter dari team)

**Alur pointer** (keluarkan C03 Xingqiu dari T02, relasi PERTAMA):
1. `P = findTeam(LT, "T02")`, `C = findKarakter(LK, "C03")`. Salah satu nullptr -> status error.
2. `findRelasi(P, C) == nullptr` -> `REL_BUKAN_ANGGOTA`.
3. Find-with-predecessor: `prev = nullptr`, `R = P->firstRelasi`. `R->child == C`? ya (alamat sama) -> berhenti, `prev` masih nullptr.
4. `prev == nullptr` -> `P->firstRelasi = R->next`. T02 jadi [C01, C02].
5. `R->next = nullptr`, `R->child = nullptr`, `deallocateRelasi(R)` -> R = nullptr.
6. Node C03 tetap di ListKarakter dan tetap dipakai T01.

Varian lain di T01 [C01, C02, C03, C04]:
- **Tengah** (C02): `prev = R(C01)`, `prev->next = R->next` -> C01 langsung ke C03.
- **Terakhir** (C04): `prev = R(C03)`, `prev->next = R->next = nullptr` -> C03 jadi ekor.
- **Satu-satunya anggota:** masuk cabang `prev == nullptr`, `firstRelasi` jadi nullptr.

**Kasus tepi:** team tidak ada, karakter tidak ada, karakter bukan anggota. Semua gagal tanpa perubahan.

**Kenapa ada di karakter.h, bukan team.h:** pembagian modul ikut PIC, dan spec f milik Dika. Yang diubah memang list relasi di dalam elemen Team, jadi fungsi ini meng-include `team.h` di `.cpp` (bukan di header, jadi tidak ada include melingkar). Logika "lepas relasi" juga dipakai ulang di spec e (`hapusRelasiKeKarakter`, P2), jadi semuanya terkumpul di satu lane.

**Viva:**
- *Kenapa karakter tidak di-delete?* Relasi hanya menyimpan referensi (`child`), bukan pemilik node karakter. Karakter yang sama bisa dipakai team lain (C03 masih di T01).
- *Kenapa bandingkan alamat, bukan nama/ID?* Alamat pasti unik dan sudah identik dengan node di ListKarakter; cukup satu perbandingan pointer tanpa membaca string.

---

## k. showAllKarakter

**Alur pointer:** `C = L.first`, cetak baris (setw), `C = C->next`, ulang sampai nullptr. Rarity dicetak `"4*"`/`"5*"`.

```
No  ID      Nama                Elemen    Role      Rarity
-----------------------------------------------------------
1   C01     Bennett             Pyro      Support   4*
```

**Kasus tepi:** list kosong -> "Belum ada karakter." dan tidak mencetak header.

**Viva:**
- *Kenapa parameter `const ListKarakter &`?* Fungsi hanya membaca; `const` mencegah perubahan tidak sengaja, `&` menghindari copy.
- *Urutannya sesuai apa?* Urutan input, karena insert selalu di akhir.

---

## Pendukung

- `deallocateKarakter(adrKarakter &C)`: `delete C; C = nullptr;` lewat referensi, jadi pointer pemanggil ikut nullptr.
- `destroyListKarakter`: simpan `next` sebelum delete. Wajib dipanggil SETELAH `destroyListTeam`, supaya tidak ada relasi yang menunjuk karakter yang sudah dibebaskan.
