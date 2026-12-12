// karakter.cpp
// Implementasi modul CHILD (Karakter) + query sisi child. PIC: Andhika.
// Progress 1: primitif list, validasi, spec b, f, h, k, destroyListKarakter.
// Progress 2: spec e, o, q, r.
// Child tidak punya back-pointer ke team (MLL Tipe A), jadi query sisi child harus menyapu list team.

#include "karakter.h"
#include "team.h"     // findTeam, findRelasi, deallocateRelasi

#include <iostream>
#include <iomanip>

using namespace std;

// ================= Primitif list Karakter =================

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
    C = nullptr;   // cegah dangling pointer di pemanggil
}

void insertLastKarakter(ListKarakter &L, adrKarakter C) {
    if (L.first == nullptr) {
        L.first = C;              // list kosong: C jadi elemen pertama
    } else {
        adrKarakter Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;          // jalan ke elemen terakhir
        }
        Q->next = C;
    }
    C->next = nullptr;
}

// ================= Validasi input Karakter =================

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

// ================= Spec Karakter =================

// spec b: semua cek dulu, alokasi paling akhir (input ditolak tidak membuat node bocor).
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

// spec h: sequential search berdasarkan idKarakter.
adrKarakter findKarakter(const ListKarakter &L, const string &idKarakter) {
    adrKarakter C = L.first;
    while (C != nullptr && C->info.idKarakter != idKarakter) {
        C = C->next;
    }
    return C;   // nullptr jika tidak ketemu atau list kosong
}

// spec f: keluarkan karakter dari satu team. Hanya node relasi yang dihapus;
// node karakter tetap ada di ListKarakter (relasi tidak memiliki karakter).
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

    // Find-with-predecessor: cari R (R->child == C, bandingkan alamat) beserta prev-nya.
    adrRelasi prev = nullptr;
    adrRelasi R = P->firstRelasi;
    while (R != nullptr && R->child != C) {
        prev = R;
        R = R->next;
    }
    // R pasti != nullptr karena findRelasi di atas sudah memastikan.

    if (prev == nullptr) {
        // Kasus relasi PERTAMA (termasuk team yang hanya punya 1 anggota).
        P->firstRelasi = R->next;
    } else {
        // Kasus TENGAH atau TERAKHIR: sambungkan prev ke node sesudah R.
        // Jika R terakhir, R->next == nullptr sehingga prev menjadi ekor baru.
        prev->next = R->next;
    }
    R->next = nullptr;
    R->child = nullptr;          // lepas referensi ke karakter; karakter TIDAK di-delete
    deallocateRelasi(R);         // R = nullptr setelah ini
    return REL_OK;
}

// helper spec e: sapu SEMUA team, lepas tiap relasi yang menunjuk C. Return jumlah relasi terhapus.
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
            adrRelasi berikut = R->next;         // simpan next SEBELUM delete
            if (R->child == C) {
                if (prev == nullptr) {
                    P->firstRelasi = berikut;    // relasi pertama / satu-satunya
                } else {
                    prev->next = berikut;        // relasi tengah / terakhir
                }
                R->next = nullptr;
                R->child = nullptr;
                deallocateRelasi(R);
                terhapus++;                      // prev tetap: node sebelum 'berikut' tidak berubah
            } else {
                prev = R;
            }
            R = berikut;
        }
        P = P->next;
    }
    return terhapus;
}

// spec e: relasi di semua team dulu, baru node karakter. Urutan ini mencegah dangling pointer.
bool deleteKarakter(ListKarakter &LK, ListTeam &LT, const string &idKarakter) {
    adrKarakter prev = nullptr;
    adrKarakter C = LK.first;
    while (C != nullptr && C->info.idKarakter != idKarakter) {
        prev = C;
        C = C->next;
    }
    if (C == nullptr) {
        return false;                // list kosong atau ID tidak ada: tidak ada perubahan
    }

    hapusRelasiKeKarakter(LT, C);    // setelah ini tidak ada R->child yang menunjuk C

    if (prev == nullptr) {
        LK.first = C->next;          // C elemen pertama (termasuk satu-satunya)
    } else {
        prev->next = C->next;        // C di tengah atau terakhir
    }
    C->next = nullptr;
    deallocateKarakter(C);
    return true;
}

// spec k: tabel semua karakter sesuai urutan input.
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
             << setw(7)  << (to_string(C->info.rarity) + "*") << endl;
        C = C->next;
        no++;
    }
}

// ================= Query sisi child (menyapu semua team) =================

// spec q
int countRelasiKarakter(const ListTeam &LT, adrKarakter C) {
    if (C == nullptr) {
        return 0;
    }
    int n = 0;
    adrTeam P = LT.first;
    while (P != nullptr) {
        if (findRelasi(P, C) != nullptr) {   // satu team paling banyak punya 1 relasi ke C
            n++;
        }
        P = P->next;
    }
    return n;
}

// spec o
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

// spec r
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

// spec r (tampilan)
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

// ================= Dealokasi total =================

// Pre: destroyListTeam sudah dipanggil, jadi tidak ada relasi yang masih menunjuk karakter.
void destroyListKarakter(ListKarakter &L) {
    adrKarakter C = L.first;
    while (C != nullptr) {
        adrKarakter nxt = C->next;   // simpan next sebelum delete
        deallocateKarakter(C);
        C = nxt;
    }
    L.first = nullptr;
}

// TODO P3: showKarakterDanTeam (spec n).
