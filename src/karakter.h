// karakter.h
// Modul CHILD (Karakter) + query sisi child. PIC: Andhika.
// Hanya meng-include mll_types.h (ListTeam dikenal dari sana). karakter.cpp boleh meng-include
// team.h (butuh findTeam, findRelasi, deallocateRelasi); itu tidak melingkar karena terjadi di .cpp.
// Child tidak punya back-pointer, jadi spec e, n, o, q, r menyapu semua team: O(T x R), R <= MAX_ANGGOTA.
// Konvensi parameter: `const List &` untuk fungsi read-only (find/show/count),
// `List &` hanya untuk fungsi yang mengubah list (insert/delete/create/destroy).

#ifndef KARAKTER_H
#define KARAKTER_H

#include "mll_types.h"

// ================= Primitif list Karakter =================

// [Andhika] createListKarakter. Post: L.first == nullptr.
void createListKarakter(ListKarakter &L);

// [Andhika] allocateKarakter. Post: node baru, info = X, next = nullptr.
adrKarakter allocateKarakter(const infoKarakter &X);

// [Andhika] deallocateKarakter. Pre: C sudah di-unlink dan TIDAK ada relasi yang menunjuk C. Post: node dibebaskan, C = nullptr.
void deallocateKarakter(adrKarakter &C);

// [Andhika] spec b (primitif) insertLastKarakter. Pre: C != nullptr, belum ada di list. Post: C jadi elemen terakhir L.
void insertLastKarakter(ListKarakter &L, adrKarakter C);

// ================= Validasi input Karakter =================

// [Andhika] isElemenValid. Return true jika e salah satu: Pyro, Hydro, Electro, Cryo, Anemo, Geo, Dendro.
bool isElemenValid(const std::string &e);

// [Andhika] isRoleValid. Return true jika r salah satu: Main DPS, Sub DPS, Support, Healer.
bool isRoleValid(const std::string &r);

// [Andhika] isRarityValid. Return true jika r == 4 atau r == 5.
bool isRarityValid(int r);

// ================= Spec Karakter =================

// [Andhika] spec b insertKarakter. Cek ID tidak kosong, unik, elemen/role/rarity valid, lalu allocate + insertLastKarakter.
// Gagal: list tidak berubah, tidak ada alokasi.
StatusInsert insertKarakter(ListKarakter &L, const infoKarakter &X);

// [Andhika] spec h findKarakter. Cari berdasarkan idKarakter. Return alamat elemen, atau nullptr jika tidak ada / list kosong.
// Dipakai lintas lane oleh spec c dan s (Abdullah): signature dibekukan sejak P1.
adrKarakter findKarakter(const ListKarakter &L, const std::string &idKarakter);

// [Andhika] spec e (helper) hapusRelasiKeKarakter. Sapu SEMUA team, unlink + deallocateRelasi tiap relasi dengan child == C.
// Return jumlah relasi yang dihapus (0 jika C == nullptr). Karakter sendiri tidak dihapus.
int hapusRelasiKeKarakter(ListTeam &LT, adrKarakter C);

// [Andhika] spec e deleteKarakter. Urutan wajib: hapusRelasiKeKarakter dulu -> unlink -> deallocateKarakter (mencegah dangling pointer).
// Return true jika terhapus, false jika idKarakter tidak ada.
bool deleteKarakter(ListKarakter &LK, ListTeam &LT, const std::string &idKarakter);

// [Andhika] spec f deleteRelasi. Keluarkan karakter dari satu team (unlink + deallocateRelasi). Team dan karakter tetap ada.
// KENAPA DI SINI (bukan team.h): pembagian modul mengikuti PIC, dan f adalah spec milik Andhika. Yang diubah memang list
// relasi di dalam elemen Team, jadi fungsi ini memakai findTeam/findRelasi/deallocateRelasi dari team.h (di-include di .cpp).
// hapusRelasiKeKarakter (spec e) memakai pola lepas relasi yang sama untuk semua team, jadi logikanya ada di satu lane.
// Return REL_OK / REL_TEAM_TIDAK_ADA / REL_KARAKTER_TIDAK_ADA / REL_BUKAN_ANGGOTA. Gagal: tidak ada perubahan.
StatusRelasi deleteRelasi(ListTeam &LT, const ListKarakter &LK, const std::string &idTeam, const std::string &idKarakter);

// [Andhika] spec k showAllKarakter. Cetak info semua karakter (urutan input). List kosong: "belum ada karakter".
void showAllKarakter(const ListKarakter &L);

// [Andhika] spec n showKarakterDanTeam. Cetak tiap karakter beserta team yang memakainya, atau "belum dipakai team".
void showKarakterDanTeam(const ListKarakter &LK, const ListTeam &LT);

// [Andhika] spec o showTeamDariKarakter. Cetak team yang memakai karakter itu, atau "belum dipakai team".
// Return false jika idKarakter tidak ada (tidak mencetak daftar).
bool showTeamDariKarakter(const ListKarakter &LK, const ListTeam &LT, const std::string &idKarakter);

// [Andhika] spec q countRelasiKarakter. Return jumlah team yang memakai C; 0 jika C == nullptr.
int countRelasiKarakter(const ListTeam &LT, adrKarakter C);

// [Andhika] spec r countKarakterTanpaRelasi. Return jumlah karakter yang tidak dipakai team mana pun (0 jika LK kosong).
int countKarakterTanpaRelasi(const ListKarakter &LK, const ListTeam &LT);

// [Andhika] spec r (helper tampilan) showKarakterTanpaRelasi. Cetak daftar karakter yang tidak dipakai team mana pun,
// atau "semua karakter sudah dipakai". Untuk layar Laporan; nilai spec r tetap dari countKarakterTanpaRelasi.
void showKarakterTanpaRelasi(const ListKarakter &LK, const ListTeam &LT);

// ================= Dealokasi total =================

// [Andhika] destroyListKarakter. Pre: destroyListTeam sudah dipanggil (tidak ada relasi tersisa). Post: L.first == nullptr.
void destroyListKarakter(ListKarakter &L);

#endif // KARAKTER_H
