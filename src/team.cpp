// team.cpp
// Implementasi fungsi Team dan Relasi
// Dikerjakan oleh: Abdullah Syafiq

#include "team.h"
#include "karakter.h"

#include <iostream>
#include <iomanip>

using namespace std;

// Operasi dasar list team

void createListTeam(ListTeam &L) {
    L.first = nullptr;
}

adrTeam allocateTeam(const infoTeam &X) {
    adrTeam P = new elmTeam;
    P->info = X;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

void deallocateTeam(adrTeam &P) {
    delete P;
    P = nullptr;
}

void insertLastTeam(ListTeam &L, adrTeam P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrTeam Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    P->next = nullptr;
}

// Validasi input

bool isTargetFloorValid(int f) {
    return f >= 1 && f <= 12;
}

bool isRatingValid(float r) {
    return r >= 0.0f && r <= 10.0f;
}

// a. insert team
StatusInsert insertTeam(ListTeam &L, const infoTeam &X) {
    if (X.idTeam.empty() || X.namaTeam.empty() || X.archetype.empty() ||
        !isTargetFloorValid(X.targetFloor) || !isRatingValid(X.rating)) {
        return INS_DATA_TIDAK_VALID;
    }
    if (findTeam(L, X.idTeam) != nullptr) {
        return INS_ID_DUPLIKAT;
    }
    adrTeam P = allocateTeam(X);
    insertLastTeam(L, P);
    return INS_OK;
}

// g. find team
adrTeam findTeam(const ListTeam &L, const string &idTeam) {
    adrTeam P = L.first;
    while (P != nullptr && P->info.idTeam != idTeam) {
        P = P->next;
    }
    return P;
}

// d. delete team, relasinya dihapus dulu baru team-nya
bool deleteTeam(ListTeam &L, const string &idTeam) {
    adrTeam prev = nullptr;
    adrTeam P = L.first;
    while (P != nullptr && P->info.idTeam != idTeam) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        return false;
    }

    deleteAllRelasi(P);

    if (prev == nullptr) {
        L.first = P->next;           // hapus elemen pertama
    } else {
        prev->next = P->next;        // hapus elemen tengah / terakhir
    }
    P->next = nullptr;
    deallocateTeam(P);
    return true;
}

// j. show all team
void showAllTeam(const ListTeam &L) {
    if (L.first == nullptr) {
        cout << "Belum ada team." << endl;
        return;
    }

    // simpan format cout, dikembalikan lagi di akhir fungsi
    ios::fmtflags flagLama = cout.flags();
    streamsize presisiLama = cout.precision();

    cout << left
         << setw(4)  << "No"
         << setw(8)  << "ID"
         << setw(22) << "Nama Team"
         << setw(14) << "Archetype"
         << setw(7)  << "Floor"
         << setw(8)  << "Rating"
         << "Anggota" << endl;
    cout << string(70, '-') << endl;

    int no = 1;
    adrTeam P = L.first;
    while (P != nullptr) {
        cout << left
             << setw(4)  << no
             << setw(8)  << P->info.idTeam
             << setw(22) << P->info.namaTeam
             << setw(14) << P->info.archetype
             << setw(7)  << P->info.targetFloor
             << setw(8)  << fixed << setprecision(1) << P->info.rating
             << countRelasiTeam(P) << "/" << MAX_ANGGOTA << endl;
        no++;
        P = P->next;
    }

    cout.flags(flagLama);
    cout.precision(presisiLama);
}

// Operasi dasar list relasi

adrRelasi allocateRelasi(adrKarakter C) {
    adrRelasi R = new elmRelasi;
    R->child = C;
    R->next = nullptr;
    return R;
}

void deallocateRelasi(adrRelasi &R) {
    delete R;
    R = nullptr;
}

void insertLastRelasi(adrTeam P, adrRelasi R) {
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = R;
    }
    R->next = nullptr;
}

void deleteAllRelasi(adrTeam P) {
    if (P == nullptr) {
        return;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        adrRelasi berikut = R->next;   // simpan dulu sebelum R dihapus
        deallocateRelasi(R);
        R = berikut;
    }
    P->firstRelasi = nullptr;
}

// i. find relasi
adrRelasi findRelasi(adrTeam P, adrKarakter C) {
    if (P == nullptr || C == nullptr) {
        return nullptr;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr && R->child != C) {   // yang dibandingkan alamatnya
        R = R->next;
    }
    return R;
}

// c. insert relasi
StatusRelasi insertRelasi(ListTeam &LT, const ListKarakter &LK, const string &idTeam, const string &idKarakter) {
    adrTeam P = findTeam(LT, idTeam);
    if (P == nullptr) {
        return REL_TEAM_TIDAK_ADA;
    }
    adrKarakter C = findKarakter(LK, idKarakter);
    if (C == nullptr) {
        return REL_KARAKTER_TIDAK_ADA;
    }
    if (findRelasi(P, C) != nullptr) {
        return REL_DUPLIKAT;
    }
    if (countRelasiTeam(P) >= MAX_ANGGOTA) {
        return REL_TEAM_PENUH;
    }
    adrRelasi R = allocateRelasi(C);
    insertLastRelasi(P, R);
    return REL_OK;
}

// p. hitung anggota satu team
int countRelasiTeam(adrTeam P) {
    if (P == nullptr) {
        return 0;
    }
    int n = 0;
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        n++;
        R = R->next;
    }
    return n;
}

// dipakai di showKarakterDariTeam dan showTeamDanKarakter
static void cetakAnggotaTeam(adrTeam P) {
    adrRelasi R = P->firstRelasi;
    if (R == nullptr) {
        cout << "  (belum ada karakter)" << endl;
        return;
    }
    cout << left
         << "  " << setw(6) << "Slot"
         << setw(8)  << "ID"
         << setw(20) << "Nama"
         << setw(10) << "Elemen"
         << setw(10) << "Role"
         << "Rarity" << endl;
    int slot = 1;
    while (R != nullptr) {
        adrKarakter C = R->child;
        cout << left
             << "  " << setw(6) << slot
             << setw(8)  << C->info.idKarakter
             << setw(20) << C->info.nama
             << setw(10) << C->info.elemen
             << setw(10) << C->info.role
             << C->info.rarity << "*" << endl;
        slot++;
        R = R->next;
    }
}

static void cetakJudulTeam(adrTeam P) {
    cout << "[" << P->info.idTeam << "] " << P->info.namaTeam
         << " (" << countRelasiTeam(P) << "/" << MAX_ANGGOTA << ")" << endl;
}

// l. show karakter dari team tertentu
bool showKarakterDariTeam(const ListTeam &L, const string &idTeam) {
    adrTeam P = findTeam(L, idTeam);
    if (P == nullptr) {
        return false;
    }
    ios::fmtflags flagLama = cout.flags();
    cetakJudulTeam(P);
    cetakAnggotaTeam(P);
    cout.flags(flagLama);
    return true;
}

// m. show semua team beserta karakternya
void showTeamDanKarakter(const ListTeam &L) {
    if (L.first == nullptr) {
        cout << "Belum ada team." << endl;
        return;
    }
    ios::fmtflags flagLama = cout.flags();
    adrTeam P = L.first;
    while (P != nullptr) {
        cetakJudulTeam(P);
        cetakAnggotaTeam(P);
        if (P->next != nullptr) {
            cout << endl;
        }
        P = P->next;
    }
    cout.flags(flagLama);
}

// p. tampilkan jumlah anggota setiap team (n/4)
void showCountRelasiSemuaTeam(const ListTeam &L) {
    if (L.first == nullptr) {
        cout << "Belum ada team." << endl;
        return;
    }
    ios::fmtflags flagLama = cout.flags();
    cout << left
         << setw(8)  << "ID"
         << setw(22) << "Nama Team"
         << "Anggota" << endl;
    cout << string(37, '-') << endl;
    adrTeam P = L.first;
    while (P != nullptr) {
        cout << left
             << setw(8)  << P->info.idTeam
             << setw(22) << P->info.namaTeam
             << countRelasiTeam(P) << "/" << MAX_ANGGOTA << endl;
        P = P->next;
    }
    cout.flags(flagLama);
}

// s. edit relasi: ganti karakter lama dengan karakter baru di team yang sama
// node relasi tidak dibuat atau dihapus, hanya pointer child-nya yang diganti,
// jadi urutan slot tetap dan team yang sudah 4/4 tetap bisa diedit
StatusRelasi editRelasi(ListTeam &LT, const ListKarakter &LK, const string &idTeam,
                        const string &idKarakterLama, const string &idKarakterBaru) {
    adrTeam P = findTeam(LT, idTeam);
    if (P == nullptr) {
        return REL_TEAM_TIDAK_ADA;
    }
    adrKarakter lama = findKarakter(LK, idKarakterLama);
    if (lama == nullptr) {
        return REL_KARAKTER_TIDAK_ADA;
    }
    adrKarakter baru = findKarakter(LK, idKarakterBaru);
    if (baru == nullptr) {
        return REL_KARAKTER_BARU_TIDAK_ADA;
    }
    if (lama == baru) {
        return REL_KARAKTER_SAMA;
    }
    adrRelasi R = findRelasi(P, lama);
    if (R == nullptr) {
        return REL_BUKAN_ANGGOTA;
    }
    if (findRelasi(P, baru) != nullptr) {
        return REL_DUPLIKAT;
    }
    R->child = baru;
    return REL_OK;
}

// Hapus semua team beserta relasinya
void destroyListTeam(ListTeam &L) {
    adrTeam P = L.first;
    while (P != nullptr) {
        adrTeam berikut = P->next;
        deleteAllRelasi(P);
        P->next = nullptr;
        deallocateTeam(P);
        P = berikut;
    }
    L.first = nullptr;
}


