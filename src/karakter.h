// karakter.h
// Fungsi untuk list Karakter (child)
// Dikerjakan oleh: Andhika Setyo Pratikno

#ifndef KARAKTER_H
#define KARAKTER_H

#include "mll_types.h"

// Operasi dasar list karakter
void createListKarakter(ListKarakter &L);
adrKarakter allocateKarakter(const infoKarakter &X);
void deallocateKarakter(adrKarakter &C);
void insertLastKarakter(ListKarakter &L, adrKarakter C);

// Validasi input
bool isElemenValid(const std::string &e);
bool isRoleValid(const std::string &r);
bool isRarityValid(int r);

// b. tambah karakter
StatusInsert insertKarakter(ListKarakter &L, const infoKarakter &X);

// h. cari karakter, nullptr jika tidak ada
adrKarakter findKarakter(const ListKarakter &L, const std::string &idKarakter);

// lepas karakter dari semua team, return jumlah relasi yang dihapus
int hapusRelasiKeKarakter(ListTeam &LT, adrKarakter C);

// e. hapus karakter beserta relasinya
bool deleteKarakter(ListKarakter &LK, ListTeam &LT, const std::string &idKarakter);

// f. keluarkan karakter dari team
StatusRelasi deleteRelasi(ListTeam &LT, const ListKarakter &LK, const std::string &idTeam, const std::string &idKarakter);

// k. tampilkan semua karakter
void showAllKarakter(const ListKarakter &L);

// n. tampilkan semua karakter beserta team yang memakainya
void showKarakterDanTeam(const ListKarakter &LK, const ListTeam &LT);

// o. tampilkan team yang memakai karakter tertentu
bool showTeamDariKarakter(const ListKarakter &LK, const ListTeam &LT, const std::string &idKarakter);

// q. hitung jumlah team yang memakai karakter
int countRelasiKarakter(const ListTeam &LT, adrKarakter C);

// r. karakter yang belum dipakai team mana pun
int countKarakterTanpaRelasi(const ListKarakter &LK, const ListTeam &LT);
void showKarakterTanpaRelasi(const ListKarakter &LK, const ListTeam &LT);

// Hapus semua karakter, dipanggil setelah destroyListTeam
void destroyListKarakter(ListKarakter &L);

#endif // KARAKTER_H
