// mll_types.h
// Struct dan tipe data untuk MLL Tipe A: Team (parent), Relasi, Karakter (child)
// Kelompok 13

#ifndef MLL_TYPES_H
#define MLL_TYPES_H

#include <string>

const int MAX_ANGGOTA = 4;   // maksimal karakter dalam satu team

// Hasil operasi relasi, dipakai menu untuk menampilkan pesan
enum StatusRelasi {
    REL_OK = 0,
    REL_TEAM_TIDAK_ADA,
    REL_KARAKTER_TIDAK_ADA,
    REL_DUPLIKAT,                    // karakter sudah ada di team itu
    REL_TEAM_PENUH,                  // anggota sudah 4
    REL_BUKAN_ANGGOTA,               // karakter tidak ada di team itu
    REL_KARAKTER_SAMA,               // edit relasi: karakter lama dan baru sama
    REL_KARAKTER_BARU_TIDAK_ADA      // edit relasi: karakter baru tidak ditemukan
};

// Hasil insert team dan karakter
enum StatusInsert {
    INS_OK = 0,
    INS_ID_DUPLIKAT,
    INS_DATA_TIDAK_VALID
};

typedef struct elmTeam     *adrTeam;
typedef struct elmRelasi   *adrRelasi;
typedef struct elmKarakter *adrKarakter;

// Child: Karakter
struct infoKarakter {
    std::string idKarakter;   // contoh: C01
    std::string nama;
    std::string elemen;       // Pyro, Hydro, Electro, Cryo, Anemo, Geo, Dendro
    std::string role;         // Main DPS, Sub DPS, Support, Healer
    int         rarity;       // 4 atau 5
};
struct elmKarakter {
    infoKarakter info;
    adrKarakter  next;
};
struct ListKarakter {
    adrKarakter first;
};

// Relasi: list yang ada di dalam setiap team
struct elmRelasi {
    adrKarakter child;        // menunjuk ke elemen di list karakter
    adrRelasi   next;
};

// Parent: Team
struct infoTeam {
    std::string idTeam;       // contoh: T01
    std::string namaTeam;
    std::string archetype;    // National, Hyperbloom, Freeze, dll
    int         targetFloor;  // lantai Spiral Abyss, 1 sampai 12
    float       rating;       // 0.0 sampai 10.0
};
struct elmTeam {
    infoTeam  info;
    adrRelasi firstRelasi;    // awal list relasi milik team ini
    adrTeam   next;
};
struct ListTeam {
    adrTeam first;
};

#endif // MLL_TYPES_H
