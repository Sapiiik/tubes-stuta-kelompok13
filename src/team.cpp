// team.cpp
// Implementasi modul PARENT (Team) + RELASI. PIC: Abdullah.
// Progress 1: primitif Team & Relasi, spec a, c, g, i, j, helper p (countRelasiTeam), destroyListTeam.
// Tanpa STL container; hanya std::string dan iostream/iomanip.

#include "team.h"
#include "karakter.h"   // findKarakter (spec c)

#include <iostream>
#include <iomanip>

using namespace std;

// ======================================================================
// Primitif list Team
// ======================================================================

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
    // Pre: P sudah di-unlink dan list relasinya sudah kosong (deleteAllRelasi dipanggil lebih dulu).
    delete P;
    P = nullptr;
}

void insertLastTeam(ListTeam &L, adrTeam P) {
    if (L.first == nullptr) {
        L.first = P;                 // list kosong: P jadi elemen pertama
    } else {
        adrTeam Q = L.first;
        while (Q->next != nullptr) { // jalan sampai elemen terakhir
            Q = Q->next;
        }
        Q->next = P;
    }
    P->next = nullptr;
}

// ======================================================================
// Validasi input Team
// ======================================================================

bool isTargetFloorValid(int f) {
    return f >= 1 && f <= 12;   // lantai Spiral Abyss 1..12
}

bool isRatingValid(float r) {
    // NaN gagal di kedua perbandingan, jadi otomatis ditolak.
    return r >= 0.0f && r <= 10.0f;
}

// ======================================================================
// Spec Team
// ======================================================================

// spec a
// Urutan cek sama dengan insertKarakter (spec b): validasi data dulu, baru cek ID duplikat.
StatusInsert insertTeam(ListTeam &L, const infoTeam &X) {
    if (X.idTeam.empty() || X.namaTeam.empty() || X.archetype.empty() ||
        !isTargetFloorValid(X.targetFloor) || !isRatingValid(X.rating)) {
        return INS_DATA_TIDAK_VALID;
    }
    if (findTeam(L, X.idTeam) != nullptr) {
        return INS_ID_DUPLIKAT;
    }
    // Semua validasi lolos: baru alokasi (tidak ada node bocor saat input ditolak).
    adrTeam P = allocateTeam(X);
    insertLastTeam(L, P);
    return INS_OK;
}

// spec g
adrTeam findTeam(const ListTeam &L, const string &idTeam) {
    adrTeam P = L.first;
    while (P != nullptr && P->info.idTeam != idTeam) {
        P = P->next;
    }
    return P;   // nullptr jika list kosong atau tidak ketemu
}

// spec j
void showAllTeam(const ListTeam &L) {
    if (L.first == nullptr) {
        cout << "Belum ada team." << endl;
        return;
    }

    // Simpan format cout supaya setprecision/fixed tidak "bocor" ke output lain.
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

// ======================================================================
// Primitif list Relasi
// ======================================================================

adrRelasi allocateRelasi(adrKarakter C) {
    adrRelasi R = new elmRelasi;
    R->child = C;       // hanya menyimpan alamat karakter; node karakter tetap milik ListKarakter
    R->next = nullptr;
    return R;
}

void deallocateRelasi(adrRelasi &R) {
    // Hanya node relasi yang dibebaskan; karakter yang ditunjuk R->child TIDAK disentuh.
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
        adrRelasi berikut = R->next;   // simpan next SEBELUM delete
        deallocateRelasi(R);
        R = berikut;
    }
    P->firstRelasi = nullptr;
}

// ======================================================================
// Spec Relasi
// ======================================================================

// spec i
adrRelasi findRelasi(adrTeam P, adrKarakter C) {
    if (P == nullptr || C == nullptr) {
        return nullptr;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr && R->child != C) {   // bandingkan ALAMAT, bukan ID
        R = R->next;
    }
    return R;
}

// spec c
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
    // new SETELAH semua validasi lolos.
    adrRelasi R = allocateRelasi(C);
    insertLastRelasi(P, R);
    return REL_OK;
}

// helper spec p (dipakai c dan j)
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

// ======================================================================
// Dealokasi total
// ======================================================================

void destroyListTeam(ListTeam &L) {
    adrTeam P = L.first;
    while (P != nullptr) {
        adrTeam berikut = P->next;   // simpan next SEBELUM delete
        deleteAllRelasi(P);          // relasi dulu, baru team
        P->next = nullptr;
        deallocateTeam(P);
        P = berikut;
    }
    L.first = nullptr;
}

// ======================================================================
// TODO P2/P3 (belum diimplementasikan, sengaja tanpa stub):
//   - deleteTeam              (spec d)  P2
//   - showKarakterDariTeam    (spec l)  P2
//   - showTeamDanKarakter     (spec m)  P2
//   - showCountRelasiSemuaTeam(spec p)  P3
//   - editRelasi              (spec s)  P3
// ======================================================================
