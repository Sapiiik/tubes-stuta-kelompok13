// team.h
// Modul PARENT (Team) + RELASI. PIC: Abdullah.
// Hanya meng-include mll_types.h. team.cpp boleh meng-include karakter.h
// (butuh findKarakter untuk spec c dan s); itu tidak melingkar karena terjadi di .cpp.
// Konvensi parameter: `const List &` untuk fungsi read-only (find/show/count),
// `List &` hanya untuk fungsi yang mengubah list (insert/delete/edit/create/destroy).

#ifndef TEAM_H
#define TEAM_H

#include "mll_types.h"

// ================= Primitif list Team =================

// [Abdullah] createListTeam. Post: L.first == nullptr.
void createListTeam(ListTeam &L);

// [Abdullah] allocateTeam. Post: node baru, info = X, firstRelasi = nullptr, next = nullptr.
adrTeam allocateTeam(const infoTeam &X);

// [Abdullah] deallocateTeam. Pre: P sudah di-unlink dan P->firstRelasi == nullptr. Post: node dibebaskan, P = nullptr.
void deallocateTeam(adrTeam &P);

// [Abdullah] spec a (primitif) insertLastTeam. Pre: P != nullptr, belum ada di list. Post: P jadi elemen terakhir L.
void insertLastTeam(ListTeam &L, adrTeam P);

// ================= Validasi input Team =================

// [Abdullah] isTargetFloorValid. Return true jika 1 <= f <= 12.
bool isTargetFloorValid(int f);

// [Abdullah] isRatingValid. Return true jika 0.0 <= r <= 10.0.
bool isRatingValid(float r);

// ================= Spec Team =================

// [Abdullah] spec a insertTeam. Cek ID/nama/archetype tidak kosong, floor & rating valid, ID unik, lalu allocate + insertLastTeam.
// Gagal: list tidak berubah, tidak ada alokasi.
StatusInsert insertTeam(ListTeam &L, const infoTeam &X);

// [Abdullah] spec g findTeam. Cari berdasarkan idTeam. Return alamat elemen, atau nullptr jika tidak ada / list kosong.
adrTeam findTeam(const ListTeam &L, const std::string &idTeam);

// [Abdullah] spec d deleteTeam. deleteAllRelasi -> unlink team -> deallocateTeam. Karakter TIDAK dihapus.
// Return true jika terhapus, false jika idTeam tidak ada.
bool deleteTeam(ListTeam &L, const std::string &idTeam);

// [Abdullah] spec j showAllTeam. Cetak info semua team (urutan input) + jumlah anggota n/4. List kosong: "belum ada team".
void showAllTeam(const ListTeam &L);

// ================= Primitif list Relasi =================

// [Abdullah] allocateRelasi. Pre: C != nullptr. Post: node relasi baru, child = C, next = nullptr.
adrRelasi allocateRelasi(adrKarakter C);

// [Abdullah] deallocateRelasi. Pre: R sudah di-unlink. Post: node relasi dibebaskan, R = nullptr. Karakter tidak disentuh.
void deallocateRelasi(adrRelasi &R);

// [Abdullah] insertLastRelasi. Pre: P, R != nullptr dan validasi spec c sudah lolos. Post: R jadi relasi terakhir P (urutan slot terjaga).
void insertLastRelasi(adrTeam P, adrRelasi R);

// [Abdullah] deleteAllRelasi. Bebaskan seluruh relasi P (simpan next sebelum delete). Post: P->firstRelasi == nullptr.
void deleteAllRelasi(adrTeam P);

// ================= Spec Relasi =================

// [Abdullah] spec i findRelasi. Bandingkan alamat (R->child == C). Return relasi, atau nullptr jika P/C null atau tidak terhubung.
// Dipakai lintas lane oleh spec e, f, n, o, q, r (Andhika): signature dibekukan sejak P1.
adrRelasi findRelasi(adrTeam P, adrKarakter C);

// [Abdullah] spec c insertRelasi. Urutan cek: team ada -> karakter ada -> belum anggota -> countRelasiTeam < MAX_ANGGOTA;
// allocate SETELAH semua cek lolos. Return REL_OK / REL_TEAM_TIDAK_ADA / REL_KARAKTER_TIDAK_ADA / REL_DUPLIKAT / REL_TEAM_PENUH.
// Gagal: tidak ada alokasi, list tidak berubah.
StatusRelasi insertRelasi(ListTeam &LT, const ListKarakter &LK, const std::string &idTeam, const std::string &idKarakter);

// [Abdullah] spec l showKarakterDariTeam. Cetak anggota team (slot 1..4) atau "belum ada karakter".
// Return false jika idTeam tidak ada (tidak mencetak daftar).
bool showKarakterDariTeam(const ListTeam &L, const std::string &idTeam);

// [Abdullah] spec m showTeamDanKarakter. Cetak tiap team beserta anggotanya. Tangani list kosong dan team tanpa anggota.
void showTeamDanKarakter(const ListTeam &L);

// [Abdullah] spec p countRelasiTeam. Return jumlah relasi (anggota) P; 0 jika P == nullptr.
int countRelasiTeam(adrTeam P);

// [Abdullah] spec p showCountRelasiSemuaTeam. Cetak "idTeam namaTeam : n/MAX_ANGGOTA" untuk tiap team.
void showCountRelasiSemuaTeam(const ListTeam &L);

// [Abdullah] spec s editRelasi. Cek: team ada -> karakter lama ada -> karakter baru ada -> lama != baru -> lama anggota
// -> baru belum anggota; lalu ganti R->child di tempat (tanpa new/delete; team 4/4 tetap boleh).
// Return REL_OK / REL_TEAM_TIDAK_ADA / REL_KARAKTER_TIDAK_ADA (lama) / REL_KARAKTER_BARU_TIDAK_ADA
// / REL_KARAKTER_SAMA / REL_BUKAN_ANGGOTA / REL_DUPLIKAT. Gagal: tidak ada perubahan.
StatusRelasi editRelasi(ListTeam &LT, const ListKarakter &LK, const std::string &idTeam,
                        const std::string &idKarakterLama, const std::string &idKarakterBaru);

// ================= Dealokasi total =================

// [Abdullah] destroyListTeam. Untuk tiap team: deleteAllRelasi lalu deallocateTeam. Post: L.first == nullptr.
// Panggil SEBELUM destroyListKarakter saat keluar program.
void destroyListTeam(ListTeam &L);

#endif // TEAM_H
