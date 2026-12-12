// team.h
// Fungsi untuk list Team (parent) dan list Relasi
// Dikerjakan oleh: Abdullah Syafiq

#ifndef TEAM_H
#define TEAM_H

#include "mll_types.h"

// Operasi dasar list team
void createListTeam(ListTeam &L);
adrTeam allocateTeam(const infoTeam &X);
void deallocateTeam(adrTeam &P);
void insertLastTeam(ListTeam &L, adrTeam P);

// Validasi input
bool isTargetFloorValid(int f);
bool isRatingValid(float r);

// a. tambah team
StatusInsert insertTeam(ListTeam &L, const infoTeam &X);

// g. cari team, nullptr jika tidak ada
adrTeam findTeam(const ListTeam &L, const std::string &idTeam);

// d. hapus team beserta relasinya
bool deleteTeam(ListTeam &L, const std::string &idTeam);

// j. tampilkan semua team
void showAllTeam(const ListTeam &L);

// Operasi dasar list relasi
adrRelasi allocateRelasi(adrKarakter C);
void deallocateRelasi(adrRelasi &R);
void insertLastRelasi(adrTeam P, adrRelasi R);
void deleteAllRelasi(adrTeam P);

// i. cek karakter di team, nullptr jika tidak ada
adrRelasi findRelasi(adrTeam P, adrKarakter C);

// c. tambah karakter ke team
StatusRelasi insertRelasi(ListTeam &LT, const ListKarakter &LK, const std::string &idTeam, const std::string &idKarakter);

// l. tampilkan karakter dari satu team
bool showKarakterDariTeam(const ListTeam &L, const std::string &idTeam);

// m. tampilkan semua team beserta karakternya
void showTeamDanKarakter(const ListTeam &L);

// p. hitung jumlah anggota team
int countRelasiTeam(adrTeam P);
void showCountRelasiSemuaTeam(const ListTeam &L);

// s. ganti karakter di team
StatusRelasi editRelasi(ListTeam &LT, const ListKarakter &LK, const std::string &idTeam,
                        const std::string &idKarakterLama, const std::string &idKarakterBaru);

// Hapus semua team, dipanggil sebelum destroyListKarakter
void destroyListTeam(ListTeam &L);

#endif // TEAM_H
