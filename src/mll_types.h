// mll_types.h
// Tipe data MLL Tipe A: Team (parent) -> Relasi -> Karakter (child).
// Kelompok 13 - Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact.
// File ini HANYA berisi konstanta, enum status, typedef, dan struct (tanpa fungsi), supaya
// team.h dan karakter.h sama-sama cukup meng-include file ini (tidak ada include melingkar).
// Catatan: di header sengaja TIDAK ada `using namespace std;` (pakai std::string eksplisit).
// `using namespace std;` hanya ditulis di file .cpp.

#ifndef MLL_TYPES_H
#define MLL_TYPES_H

#include <string>   // hanya std::string; tanpa STL container

// ---------- Konstanta domain ----------
const int MAX_ANGGOTA = 4;   // batas karakter per team (aturan party Genshin)

// ---------- Status operasi relasi (spec c, f, i, s) ----------
// Dipakai menu untuk mencetak pesan error yang spesifik.
enum StatusRelasi {
    REL_OK = 0,                      // operasi berhasil
    REL_TEAM_TIDAK_ADA,              // idTeam tidak ditemukan
    REL_KARAKTER_TIDAK_ADA,          // idKarakter (atau karakter lama pada spec s) tidak ditemukan
    REL_DUPLIKAT,                    // karakter sudah menjadi anggota team itu
    REL_TEAM_PENUH,                  // team sudah berisi MAX_ANGGOTA karakter
    REL_BUKAN_ANGGOTA,               // karakter ada, tetapi bukan anggota team itu (spec f, i, s)
    REL_KARAKTER_SAMA,               // spec s: karakter lama == karakter baru
    REL_KARAKTER_BARU_TIDAK_ADA      // spec s: idKarakter baru tidak ditemukan
};

// ---------- Status insert elemen (spec a, b) ----------
enum StatusInsert {
    INS_OK = 0,                      // elemen berhasil ditambahkan
    INS_ID_DUPLIKAT,                 // ID sudah ada di list
    INS_DATA_TIDAK_VALID             // ID kosong atau atribut di luar domain
};

// ---------- Typedef pointer ----------
typedef struct elmTeam     *adrTeam;
typedef struct elmRelasi   *adrRelasi;
typedef struct elmKarakter *adrKarakter;

// ---------- CHILD: Karakter (lane Andhika) ----------
struct infoKarakter {
    std::string idKarakter;   // kunci unik, contoh "C01"
    std::string nama;         // "Bennett"
    std::string elemen;       // Pyro/Hydro/Electro/Cryo/Anemo/Geo/Dendro
    std::string role;         // Main DPS / Sub DPS / Support / Healer
    int         rarity;       // 4 atau 5 (bintang)
};
struct elmKarakter {
    infoKarakter info;
    adrKarakter  next;        // TANPA back-pointer ke team (definisi Tipe A)
};
struct ListKarakter {
    adrKarakter first;
};

// ---------- RELASI: list di dalam tiap elemen Team ----------
struct elmRelasi {
    adrKarakter child;        // referensi ke elemen di ListKarakter (tidak memiliki node itu)
    adrRelasi   next;
};

// ---------- PARENT: Team Comp (lane Abdullah) ----------
struct infoTeam {
    std::string idTeam;       // kunci unik, contoh "T01"
    std::string namaTeam;     // "National"
    std::string archetype;    // National / Hyperbloom / Freeze / Vaporize / Mono Geo ...
    int         targetFloor;  // 1..12 (lantai Spiral Abyss)
    float       rating;       // 0.0 .. 10.0
};
struct elmTeam {
    infoTeam  info;
    adrRelasi firstRelasi;    // kepala list relasi milik team ini (berperan seperti L.first)
    adrTeam   next;
};
struct ListTeam {
    adrTeam first;
};

#endif // MLL_TYPES_H
