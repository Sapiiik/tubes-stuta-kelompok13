# Rancangan Awal — Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact

Kelompok 13 · MLL Tipe A · Abdullah Syafiq (103062500186) & Andhika Setyo Pratikno / Dika (103062500183) · Asprak: Wulang Dhanadipa

Status: **DRAFT untuk review** — belum ada kode atau desain Figma.

---

## 1. Desain struct (Parent, Child, Relasi)

```cpp
#include <iostream>
#include <string>
using namespace std;

const int MAX_ANGGOTA = 4;            // batas karakter per team (aturan party Genshin)

typedef struct elmTeam     *adrTeam;
typedef struct elmRelasi   *adrRelasi;
typedef struct elmKarakter *adrKarakter;

// ---------- CHILD: Karakter (lane Dika) ----------
struct infoKarakter {
    string idKarakter;   // kunci unik, contoh "C01"
    string nama;         // "Bennett"
    string elemen;       // Pyro/Hydro/Electro/Cryo/Anemo/Geo/Dendro
    string role;         // Main DPS / Sub DPS / Support / Healer (label komunitas)
    int    rarity;       // 4 atau 5 (bintang)
};
struct elmKarakter {
    infoKarakter info;
    adrKarakter  next;
};
struct ListKarakter {
    adrKarakter first;
};

// ---------- RELASI: berada di dalam elemen Team (Tipe A) ----------
struct elmRelasi {
    adrKarakter child;   // menunjuk elemen di ListKarakter (bukan salinan data)
    adrRelasi   next;
};

// ---------- PARENT: Team Comp (lane Abdullah) ----------
struct infoTeam {
    string idTeam;       // kunci unik, contoh "T01"
    string namaTeam;     // "National Team"
    string archetype;    // Vaporize / Hyperbloom / Freeze / Mono Geo ...
    int    targetFloor;  // 1..12 (lantai Spiral Abyss)
    float  rating;       // 0.0 .. 10.0 (penilaian tim oleh user)
};
struct elmTeam {
    infoTeam  info;
    adrRelasi firstRelasi;   // kepala list relasi milik team ini
    adrTeam   next;
};
struct ListTeam {
    adrTeam first;
};
```

Keputusan desain (dan cara menjelaskannya saat tanya-jawab):

| Keputusan | Alasan |
|---|---|
| Relasi hanya menyimpan pointer `child` | Data karakter tidak diduplikasi; edit info karakter langsung terlihat di semua team. |
| Child tanpa back-pointer | Sesuai definisi Tipe A di PDF. Konsekuensinya spec e, n, o, q, r harus menyapu semua team: O(T × R), R ≤ 4. |
| Tidak menyimpan `jumlahAnggota` di `infoTeam` | Nilai turunan bisa tidak sinkron; dihitung via `countRelasi` (spec p). Batas 4 dicek memakai fungsi itu. |
| `idTeam` / `idKarakter` unik | Find dan validasi duplikat berbasis ID, bukan nama. |
| Insert elemen di akhir list (`insertLast`) | Urutan tampil = urutan input, sama dengan contoh di PDF. |

Validasi domain:
1. Satu team maksimal 4 karakter.
2. Satu karakter tidak boleh dua kali di team yang sama.
3. Satu karakter boleh dipakai di banyak team (inilah sisi M-to-N).
4. ID baru tidak boleh sudah ada di list.

### Data dummy resmi

**Team (5)**

| ID | namaTeam | archetype | targetFloor | rating | Anggota (urutan slot) |
|---|---|---|---|---|---|
| T01 | National | National | 12 | 9.0 | C01 Xiangling, C02 Bennett, C03 Xingqiu, C04 Chongyun |
| T02 | Hyperbloom | Hyperbloom | 12 | 9.5 | C05 Nahida, C06 Raiden Shogun, C03 Xingqiu, C07 Yelan |
| T03 | Freeze Ayaka | Freeze | 12 | 9.2 | C08 Kamisato Ayaka, C09 Shenhe, C10 Kaedehara Kazuha, C11 Sangonomiya Kokomi |
| T04 | Hu Tao Double Hydro | Vaporize | 12 | 9.3 | C12 Hu Tao, C03 Xingqiu, C07 Yelan, C13 Zhongli |
| T05 | Mono Geo | Mono Geo | 11 | 8.0 | C14 Noelle, C13 Zhongli, C15 Albedo (3/4) |

Total 19 relasi.

**Karakter (18 di data awal + 1 untuk demo input)**

| ID | nama | elemen | role | rarity |
|---|---|---|---|---|
| C01 | Xiangling | Pyro | Sub DPS | 4 |
| C02 | Bennett | Pyro | Support | 4 |
| C03 | Xingqiu | Hydro | Sub DPS | 4 |
| C04 | Chongyun | Cryo | Sub DPS | 4 |
| C05 | Nahida | Dendro | Sub DPS | 5 |
| C06 | Raiden Shogun | Electro | Main DPS | 5 |
| C07 | Yelan | Hydro | Sub DPS | 5 |
| C08 | Kamisato Ayaka | Cryo | Main DPS | 5 |
| C09 | Shenhe | Cryo | Support | 5 |
| C10 | Kaedehara Kazuha | Anemo | Support | 5 |
| C11 | Sangonomiya Kokomi | Hydro | Healer | 5 |
| C12 | Hu Tao | Pyro | Main DPS | 5 |
| C13 | Zhongli | Geo | Support | 5 |
| C14 | Noelle | Geo | Main DPS | 4 |
| C15 | Albedo | Geo | Sub DPS | 5 |
| C16 | Fischl | Electro | Sub DPS | 4 |
| C17 | Furina | Hydro | Sub DPS | 5 |
| C18 | Gorou | Geo | Support | 4 |
| C19 | Kirara | Dendro | Support | 4 |

C19 Kirara **tidak** dimuat di data awal. Dipakai sebagai contoh input saat demo spec b.

Elemen dan rarity sesuai data resmi game. Role adalah label komunitas (bukan atribut in-game), dipilih sesuai fungsi karakter di team-nya: Bennett support/healer, Kokomi healer, Zhongli shielder (dikategorikan Support).

Karakter tanpa team: Fischl, Furina, Gorou (spec r). Saat demo, Gorou di-insert ke T05 (spec c) sehingga Mono Geo jadi lengkap 4 (komposisi standar Noelle/Zhongli/Albedo/Gorou); insert karakter ke-5 lalu ditolak.
Xingqiu dipakai 3 team (T01, T02, T04) dan Zhongli 2 team: demo M-to-N untuk spec n/o/q.

---

## 2. Pembagian 19 spec (PIC)

| Spec | Nama fungsi (kasus) | Bobot | PIC | Target |
|---|---|---|---|---|
| a | Insert team | 5 | Abdullah | P1 |
| b | Insert karakter | 5 | Dika | P1 |
| c | Insert relasi (tambah karakter ke team, cek maks 4 & duplikat) | 5 | Abdullah | P1 |
| d | Delete team (hapus seluruh relasinya dulu) | 5 | Abdullah | P2 |
| e | Delete karakter (sapu & hapus relasi di semua team dulu) | 5 | Dika | P2 |
| f | Delete relasi (keluarkan karakter dari team) | 5 | Dika | P1 |
| g | Find team | 5 | Abdullah | P1 |
| h | Find karakter | 5 | Dika | P1 |
| i | Find relasi (cek karakter X ada di team Y) | 5 | Abdullah | P1 (dimajukan: dipakai f) |
| j | Show all team | 5 | Abdullah | P1 |
| k | Show all karakter | 5 | Dika | P1 |
| l | Show karakter dari team tertentu | 5 | Abdullah | P2 |
| m | Show tiap team beserta karakternya | 5 | Abdullah | P2 |
| n | Show tiap karakter beserta team yang memakainya | 10 | Dika | P3 |
| o | Show team yang memakai karakter tertentu | 5 | Dika | P2 |
| p | Count relasi (jumlah anggota) tiap team | 5 | Abdullah | P3 |
| q | Count relasi karakter tertentu (dipakai di berapa team) | 5 | Dika | P2 |
| r | Count karakter tanpa relasi (belum dipakai team mana pun) | 5 | Dika | P2 |
| s | Edit relasi / ganti karakter di team tertentu | 5 | Abdullah | P3 |

Total: **Abdullah 50 poin** (a, c, d, g, i, j, l, m, p, s) · **Dika 50 poin** (b, e, f, h, k, n, o, q, r).

Ketergantungan antar-lane yang perlu disepakati:
- `e` (Dika) memanggil `f` (Dika) untuk tiap team: cukup dalam satu lane.
- `c` dan `s` (Abdullah) memanggil `h` (Dika) untuk mencari karakter: sepakati signature `findKarakter` di P1.
- `d` (Abdullah) tidak menyentuh list karakter.

Pembagian per progress: P1 Abdullah 25 / Dika 20 (total 45 poin, i dimajukan), P2 Abdullah 15 / Dika 20, P3 masing-masing 10.

Aturan implementasi:
- **c Insert relasi:** urutan cek: team ada → karakter ada → belum di team → `countRelasi < 4`. `new` node relasi **setelah** semua cek lolos (kalau sebelumnya, percobaan yang ditolak bocor). Masuk di akhir supaya urutan slot 1–4 terjaga.
- **d Delete team:** unlink team → loop relasi (simpan `next` sebelum `delete`) → `firstRelasi = nullptr` → `delete` team. Karakter tetap ada.
- **e Delete karakter:** sapu semua team, hapus tiap relasi dengan `R->child == C` (bandingkan alamat pointer) → baru unlink & `delete` karakter. Urutan terbalik = dangling pointer.
- **s Edit relasi:** cek team ada, karakter lama ada di team, karakter baru ada, belum di team, lama ≠ baru → ganti `R->child` di tempat. Team 4/4 tetap boleh swap (jumlah tidak berubah).
- **Delete umum:** satu loop find-with-predecessor: `prev == nullptr` → deleteFirst (juga kasus 1 elemen), selain itu deleteAfter (tengah/akhir).
- **Keluar program:** dealokasi relasi tiap team → team → karakter.
- **Input menu:** `cin.clear()` + `cin.ignore(numeric_limits<streamsize>::max(), '\n')` supaya tidak infinite loop saat user ketik huruf.
- **Cek leak:** utamakan Dr. Memory (MinGW, compile `-g -gdwarf-2 -fno-inline -static-libgcc -static-libstdc++`) atau valgrind via WSL. ASan tidak jalan di MinGW GCC dan tidak mendeteksi leak di Windows. Cadangan: counter global node hidup, `assert(g_alive == 0)` setelah destroy.

---

## 3. Rancangan UI/UX (Figma / FigJam)

Program aslinya console C++. Desain Figma memetakan menu console. Versi "GUI konsep" opsional, untuk presentasi saja.

### User flow (FigJam)

```mermaid
flowchart TD
    M[S0 Main Menu] --> T[S1 Kelola Team]
    M --> K[S2 Kelola Karakter]
    M --> R[S3 Komposisi Tim]
    M --> L[S4 Laporan & Statistik]
    M --> X[Keluar: dealokasi semua list]
    T --> Ta[a Tambah team] & Td[d Hapus team + konfirmasi] & Tg[g Cari team] & Tj[j Semua team]
    K --> Kb[b Tambah karakter] & Ke[e Hapus karakter + peringatan dipakai N team] & Kh[h Cari karakter] & Kk[k Semua karakter]
    R --> Rp[Pilih team] --> Slot[Tampilan 4 slot + l anggota team]
    Slot --> Rc[c Tambah ke slot kosong] & Rf[f Keluarkan dari team] & Ri[i Cek karakter di team] & Rs[s Ganti karakter]
    L --> Lm[m Team + karakter] & Ln[n Karakter + team] & Lo[o Team pemakai karakter X] & Lp[p Jumlah anggota tiap team] & Lq[q Jumlah team karakter X] & Lr[r Karakter belum dipakai]
```

### Daftar layar

| Layar | Isi | Spec |
|---|---|---|
| S0 Main Menu | 4 menu + keluar; ringkasan jumlah team & karakter | — |
| S1 Kelola Team | form tambah, tabel team, cari by ID, hapus dengan konfirmasi ("Team punya 3 anggota, tetap hapus?") | a, d, g, j |
| S2 Kelola Karakter | form tambah (pilihan elemen/role, rarity 4/5), tabel karakter, cari, hapus dengan peringatan jumlah team terdampak | b, e, h, k |
| S3 Komposisi Tim | pilih team → **4 kotak slot** (terisi/kosong); tombol tambah/keluarkan/ganti; cek keanggotaan | c, f, i, l, s |
| S4 Laporan | tab: per team, per karakter, pemakai karakter X, statistik jumlah, karakter belum dipakai | m, n, o, p, q, r |
| State umum | toast error: team penuh, karakter sudah di team, ID tidak ditemukan, list kosong | — |

Semua 19 spec terpetakan.

Setup Figma MCP: terhubung (akun Abdullah Syafiq, plan student, Full seat).

---

## 4. Roadmap

Tanggal mengikuti PDF persis (dikonfirmasi pengumuman kelas). Semua jam 23:59 WIB.

| Tahap | Deadline | Kode | Dokumen / Desain | Abdullah | Dika |
|---|---|---|---|---|---|
| Setup | 3 Des | repo git + `gh`, struktur folder, header `.h` final, menu kosong, data dummy | — | header team/relasi | header karakter |
| **P1 (40%)** | **6 Des 23:59 WIB** | a, b, c, f, g, h, i, j, k | (1) isian Form Rancangan Awal, (2) kode compile & jalan, (3) dokumen P1 template Bagian C + diagram MLL, (4) FigJam user flow + kerangka S0–S4 | a, c, g, i, j | b, f, h, k |
| **P2 (80%)** | 13 Des, 23:59 | + d, e, l, m, o, q, r; test driver edge-case | update dokumen; wireframe Figma S0–S4 | d, l, m | e, o, q, r |
| **P3 (100%)** | 20 Des, 23:59 | + n, p, s; audit memori (Dr. Memory / WSL valgrind); dealokasi saat keluar | dokumen final; mockup Figma final | p, s | n |
| Presentasi | 22–27 Des | demo 15 menit | simulasi viva tiap anggota (min. 2 sesi) | latihan spec sendiri | latihan spec sendiri |

Struktur folder usulan:

```
src/team.h  src/team.cpp         (parent + relasi — Abdullah)
src/karakter.h src/karakter.cpp  (child — Dika)
src/main.cpp                     (menu + data dummy — bersama)
tests/test_main.cpp              (assert-based)
docs/                            (rancangan, laporan)
```
