// karakter.cpp
// Implementasi fungsi Karakter
// Dikerjakan oleh: Andhika Setyo Pratikno

#include "karakter.h"
#include "team.h"

#include <iostream>
#include <iomanip>

using namespace std;

// Operasi dasar list karakter

void createListKarakter(ListKarakter &L) {
    L.first = nullptr;
}

adrKarakter allocateKarakter(const infoKarakter &X) {
    adrKarakter C = new elmKarakter;
    C->info = X;
    C->next = nullptr;
    return C;
}

void deallocateKarakter(adrKarakter &C) {
    delete C;
    C = nullptr;
}

void insertLastKarakter(ListKarakter &L, adrKarakter C) {
    if (L.first == nullptr) {
        L.first = C;
    } else {
        adrKarakter Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
    C->next = nullptr;
}

// Validasi input

bool isElemenValid(const string &e) {
    return e == "Pyro" || e == "Hydro" || e == "Electro" || e == "Cryo" ||
           e == "Anemo" || e == "Geo" || e == "Dendro";
}

bool isRoleValid(const string &r) {
    return r == "Main DPS" || r == "Sub DPS" || r == "Support" || r == "Healer";
}

bool isRarityValid(int r) {
    return r == 4 || r == 5;
}

// b. insert karakter
StatusInsert insertKarakter(ListKarakter &L, const infoKarakter &X) {
    if (X.idKarakter.empty() || X.nama.empty() ||
        !isElemenValid(X.elemen) || !isRoleValid(X.role) || !isRarityValid(X.rarity)) {
        return INS_DATA_TIDAK_VALID;
    }
    if (findKarakter(L, X.idKarakter) != nullptr) {
        return INS_ID_DUPLIKAT;
    }
    insertLastKarakter(L, allocateKarakter(X));
    return INS_OK;
}

// h. find karakter
adrKarakter findKarakter(const ListKarakter &L, const string &idKarakter) {
    adrKarakter C = L.first;
    while (C != nullptr && C->info.idKarakter != idKarakter) {
        C = C->next;
    }
    return C;
}

// f. delete relasi, karakternya sendiri tidak ikut terhapus
StatusRelasi deleteRelasi(ListTeam &LT, const ListKarakter &LK,
                          const string &idTeam, const string &idKarakter) {
    adrTeam P = findTeam(LT, idTeam);
    if (P == nullptr) {
        return REL_TEAM_TIDAK_ADA;
    }
    adrKarakter C = findKarakter(LK, idKarakter);
    if (C == nullptr) {
        return REL_KARAKTER_TIDAK_ADA;
    }
    if (findRelasi(P, C) == nullptr) {
        return REL_BUKAN_ANGGOTA;
    }

    // cari relasi yang mau dihapus beserta elemen sebelumnya
    adrRelasi prev = nullptr;
    adrRelasi R = P->firstRelasi;
    while (R != nullptr && R->child != C) {
        prev = R;
        R = R->next;
    }

    if (prev == nullptr) {
        P->firstRelasi = R->next;    // hapus relasi pertama
    } else {
        prev->next = R->next;        // hapus relasi tengah / terakhir
    }
    R->next = nullptr;
    R->child = nullptr;
    deallocateRelasi(R);
    return REL_OK;
}

// cek semua team, hapus setiap relasi yang menunjuk ke C
int hapusRelasiKeKarakter(ListTeam &LT, adrKarakter C) {
    if (C == nullptr) {
        return 0;
    }
    int terhapus = 0;
    adrTeam P = LT.first;
    while (P != nullptr) {
        adrRelasi prev = nullptr;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            adrRelasi berikut = R->next;    // simpan dulu sebelum R dihapus
            if (R->child == C) {
                if (prev == nullptr) {
                    P->firstRelasi = berikut;
                } else {
                    prev->next = berikut;
                }
                R->next = nullptr;
                R->child = nullptr;
                deallocateRelasi(R);
                terhapus++;
            } else {
                prev = R;
            }
            R = berikut;
        }
        P = P->next;
    }
    return terhapus;
}

// e. delete karakter
// relasinya dihapus dulu supaya tidak ada team yang menunjuk ke karakter yang sudah dihapus
bool deleteKarakter(ListKarakter &LK, ListTeam &LT, const string &idKarakter) {
    adrKarakter prev = nullptr;
    adrKarakter C = LK.first;
    while (C != nullptr && C->info.idKarakter != idKarakter) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        return false;
    }

    hapusRelasiKeKarakter(LT, C);

    if (prev == nullptr) {
        LK.first = C->next;          // hapus elemen pertama
    } else {
        prev->next = C->next;        // hapus elemen tengah / terakhir
    }
    C->next = nullptr;
    deallocateKarakter(C);
    return true;
}

// k. show all karakter
void showAllKarakter(const ListKarakter &L) {
    if (L.first == nullptr) {
        cout << "Belum ada karakter." << endl;
        return;
    }
    cout << left
         << setw(4)  << "No"
         << setw(8)  << "ID"
         << setw(20) << "Nama"
         << setw(10) << "Elemen"
         << setw(10) << "Role"
         << setw(7)  << "Rarity" << endl;
    cout << string(59, '-') << endl;

    int no = 1;
    adrKarakter C = L.first;
    while (C != nullptr) {
        cout << left
             << setw(4)  << no
             << setw(8)  << C->info.idKarakter
             << setw(20) << C->info.nama
             << setw(10) << C->info.elemen
             << setw(10) << C->info.role
             << C->info.rarity << "*" << endl;
        C = C->next;
        no++;
    }
}

// n. show semua karakter beserta team yang memakainya
// karakter tidak punya pointer ke team, jadi untuk tiap karakter semua team dicek satu per satu
void showKarakterDanTeam(const ListKarakter &LK, const ListTeam &LT) {
    if (LK.first == nullptr) {
        cout << "Belum ada karakter." << endl;
        return;
    }
    adrKarakter C = LK.first;
    while (C != nullptr) {
        cout << "[" << C->info.idKarakter << "] " << C->info.nama
             << " (" << C->info.elemen << ", " << C->info.role << ", " << C->info.rarity << "*)" << endl;
        int n = 0;
        adrTeam P = LT.first;
        while (P != nullptr) {
            if (findRelasi(P, C) != nullptr) {
                n++;
                cout << "  " << n << ". " << P->info.idTeam << " - " << P->info.namaTeam
                     << " (" << P->info.archetype << ")" << endl;
            }
            P = P->next;
        }
        if (n == 0) {
            cout << "  (belum dipakai team mana pun)" << endl;
        }
        if (C->next != nullptr) {
            cout << endl;
        }
        C = C->next;
    }
}

// q. hitung jumlah team yang memakai karakter C
// karakter tidak punya pointer ke team, jadi semua team dicek satu per satu
int countRelasiKarakter(const ListTeam &LT, adrKarakter C) {
    if (C == nullptr) {
        return 0;
    }
    int n = 0;
    adrTeam P = LT.first;
    while (P != nullptr) {
        if (findRelasi(P, C) != nullptr) {
            n++;
        }
        P = P->next;
    }
    return n;
}

// o. show team yang memakai karakter tertentu
bool showTeamDariKarakter(const ListKarakter &LK, const ListTeam &LT, const string &idKarakter) {
    adrKarakter C = findKarakter(LK, idKarakter);
    if (C == nullptr) {
        return false;
    }
    cout << "[" << C->info.idKarakter << "] " << C->info.nama << " dipakai di:" << endl;
    int n = 0;
    adrTeam P = LT.first;
    while (P != nullptr) {
        if (findRelasi(P, C) != nullptr) {
            n++;
            cout << "  " << n << ". " << P->info.idTeam << " - " << P->info.namaTeam
                 << " (" << P->info.archetype << ")" << endl;
        }
        P = P->next;
    }
    if (n == 0) {
        cout << "  (belum dipakai team mana pun)" << endl;
    }
    return true;
}

// r. hitung karakter yang belum dipakai team mana pun
int countKarakterTanpaRelasi(const ListKarakter &LK, const ListTeam &LT) {
    int n = 0;
    adrKarakter C = LK.first;
    while (C != nullptr) {
        if (countRelasiKarakter(LT, C) == 0) {
            n++;
        }
        C = C->next;
    }
    return n;
}

// tampilkan daftar karakter yang belum dipakai
void showKarakterTanpaRelasi(const ListKarakter &LK, const ListTeam &LT) {
    if (LK.first == nullptr) {
        cout << "Belum ada karakter." << endl;
        return;
    }
    int n = 0;
    adrKarakter C = LK.first;
    while (C != nullptr) {
        if (countRelasiKarakter(LT, C) == 0) {
            n++;
            cout << "  " << n << ". " << C->info.idKarakter << " - " << C->info.nama
                 << " (" << C->info.elemen << ", " << C->info.role << ")" << endl;
        }
        C = C->next;
    }
    if (n == 0) {
        cout << "  Semua karakter sudah dipakai." << endl;
    }
}

// Hapus semua karakter, dipanggil setelah destroyListTeam
void destroyListKarakter(ListKarakter &L) {
    adrKarakter C = L.first;
    while (C != nullptr) {
        adrKarakter nxt = C->next;
        deallocateKarakter(C);
        C = nxt;
    }
    L.first = nullptr;
}

