// tests/test_main.cpp
// Test otomatis Progress 1 (spec a, b, c, f, g, h, i, j, k) tanpa framework, pakai assert.
//
// Compile & jalankan dari root project:
//   g++ -std=c++11 -Wall -Wextra -I src tests/test_main.cpp src/team.cpp src/karakter.cpp -o test_main.exe
//   .\test_main.exe
//
// Jangan compile dengan -DNDEBUG (assert akan mati).

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include "mll_types.h"
#include "team.h"
#include "karakter.h"

using namespace std;

static int g_lulus = 0;

#define CEK(kondisi)                                                         \
    do {                                                                     \
        assert(kondisi);                                                     \
        g_lulus++;                                                           \
    } while (0)

// ---------------------------------------------------------------- helper

// Tangkap output cout dari fungsi show (j/k) supaya bisa dicek isinya.
class TangkapCout {
public:
    TangkapCout() : lama(cout.rdbuf(buf.rdbuf())) {}
    ~TangkapCout() { cout.rdbuf(lama); }
    string isi() const { return buf.str(); }
private:
    ostringstream buf;
    streambuf *lama;
};

infoTeam team(const string &id, const string &nama, const string &arc, int floor, float rating) {
    infoTeam X;
    X.idTeam = id; X.namaTeam = nama; X.archetype = arc; X.targetFloor = floor; X.rating = rating;
    return X;
}

infoKarakter kar(const string &id, const string &nama, const string &el, const string &role, int rar) {
    infoKarakter X;
    X.idKarakter = id; X.nama = nama; X.elemen = el; X.role = role; X.rarity = rar;
    return X;
}

int hitungTeam(const ListTeam &L) {
    int n = 0;
    for (adrTeam P = L.first; P != nullptr; P = P->next) n++;
    return n;
}

int hitungKarakter(const ListKarakter &L) {
    int n = 0;
    for (adrKarakter C = L.first; C != nullptr; C = C->next) n++;
    return n;
}

// Urutan ID anggota team, mis. "C01,C02,C03,C04" (memeriksa urutan slot & sambungan next).
string urutanAnggota(adrTeam P) {
    string s;
    for (adrRelasi R = P->firstRelasi; R != nullptr; R = R->next) {
        if (!s.empty()) s += ",";
        s += R->child->info.idKarakter;
    }
    return s;
}

// Data dummy resmi (sama dengan main.cpp: 18 karakter, 5 team, 19 relasi).
void muatDummy(ListTeam &LT, ListKarakter &LK) {
    infoKarakter K[] = {
        kar("C01", "Xiangling", "Pyro", "Sub DPS", 4),       kar("C02", "Bennett", "Pyro", "Support", 4),
        kar("C03", "Xingqiu", "Hydro", "Sub DPS", 4),        kar("C04", "Chongyun", "Cryo", "Sub DPS", 4),
        kar("C05", "Nahida", "Dendro", "Sub DPS", 5),        kar("C06", "Raiden Shogun", "Electro", "Main DPS", 5),
        kar("C07", "Yelan", "Hydro", "Sub DPS", 5),          kar("C08", "Kamisato Ayaka", "Cryo", "Main DPS", 5),
        kar("C09", "Shenhe", "Cryo", "Support", 5),          kar("C10", "Kaedehara Kazuha", "Anemo", "Support", 5),
        kar("C11", "Sangonomiya Kokomi", "Hydro", "Healer", 5), kar("C12", "Hu Tao", "Pyro", "Main DPS", 5),
        kar("C13", "Zhongli", "Geo", "Support", 5),          kar("C14", "Noelle", "Geo", "Main DPS", 4),
        kar("C15", "Albedo", "Geo", "Sub DPS", 5),           kar("C16", "Fischl", "Electro", "Sub DPS", 4),
        kar("C17", "Furina", "Hydro", "Sub DPS", 5),         kar("C18", "Gorou", "Geo", "Support", 4)
    };
    for (int i = 0; i < 18; i++) assert(insertKarakter(LK, K[i]) == INS_OK);

    infoTeam T[] = {
        team("T01", "National", "National", 12, 9.0f),
        team("T02", "Hyperbloom", "Hyperbloom", 12, 9.5f),
        team("T03", "Freeze Ayaka", "Freeze", 12, 9.2f),
        team("T04", "Hu Tao Double Hydro", "Vaporize", 12, 9.3f),
        team("T05", "Mono Geo", "Mono Geo", 11, 8.0f)
    };
    for (int i = 0; i < 5; i++) assert(insertTeam(LT, T[i]) == INS_OK);

    const char *R[][2] = {
        {"T01", "C01"}, {"T01", "C02"}, {"T01", "C03"}, {"T01", "C04"},
        {"T02", "C05"}, {"T02", "C06"}, {"T02", "C03"}, {"T02", "C07"},
        {"T03", "C08"}, {"T03", "C09"}, {"T03", "C10"}, {"T03", "C11"},
        {"T04", "C12"}, {"T04", "C03"}, {"T04", "C07"}, {"T04", "C13"},
        {"T05", "C14"}, {"T05", "C13"}, {"T05", "C15"}
    };
    for (int i = 0; i < 19; i++) assert(insertRelasi(LT, LK, R[i][0], R[i][1]) == REL_OK);
}

// ---------------------------------------------------------------- test

void testListKosong() {
    ListTeam LT; ListKarakter LK;
    createListTeam(LT); createListKarakter(LK);

    CEK(LT.first == nullptr && LK.first == nullptr);
    CEK(findTeam(LT, "T01") == nullptr);                       // g pada list kosong
    CEK(findKarakter(LK, "C01") == nullptr);                   // h pada list kosong
    CEK(findRelasi(nullptr, nullptr) == nullptr);              // i dengan pointer null
    CEK(insertRelasi(LT, LK, "T01", "C01") == REL_TEAM_TIDAK_ADA);
    CEK(deleteRelasi(LT, LK, "T01", "C01") == REL_TEAM_TIDAK_ADA);
    {
        TangkapCout t; showAllTeam(LT);
        CEK(t.isi().find("Belum ada team.") != string::npos);          // j kosong
    }
    {
        TangkapCout t; showAllKarakter(LK);
        CEK(t.isi().find("Belum ada karakter.") != string::npos);      // k kosong
    }
    destroyListTeam(LT); destroyListKarakter(LK);              // destroy list kosong aman
    CEK(LT.first == nullptr && LK.first == nullptr);
    cout << "[LULUS] list kosong\n";
}

void testInsertTeam() {   // spec a
    ListTeam LT; createListTeam(LT);

    CEK(insertTeam(LT, team("T01", "National", "National", 12, 9.0f)) == INS_OK);
    CEK(insertTeam(LT, team("T02", "Hyperbloom", "Hyperbloom", 1, 0.0f)) == INS_OK);   // batas bawah
    CEK(insertTeam(LT, team("T03", "Freeze", "Freeze", 12, 10.0f)) == INS_OK);         // batas atas
    CEK(hitungTeam(LT) == 3);
    CEK(LT.first->info.idTeam == "T01");                                   // insert LAST: urutan terjaga
    CEK(LT.first->next->next->info.idTeam == "T03");
    CEK(LT.first->next->next->next == nullptr);
    CEK(LT.first->firstRelasi == nullptr);                                  // team baru belum punya anggota

    CEK(insertTeam(LT, team("T01", "Lain", "Lain", 10, 5.0f)) == INS_ID_DUPLIKAT);
    // Validasi (B2 + floor 1..12)
    CEK(insertTeam(LT, team("", "X", "X", 10, 5.0f)) == INS_DATA_TIDAK_VALID);         // ID kosong
    CEK(insertTeam(LT, team("T09", "", "X", 10, 5.0f)) == INS_DATA_TIDAK_VALID);       // nama kosong (B2)
    CEK(insertTeam(LT, team("T09", "X", "", 10, 5.0f)) == INS_DATA_TIDAK_VALID);       // archetype kosong (B2)
    CEK(insertTeam(LT, team("T09", "X", "X", 0, 5.0f)) == INS_DATA_TIDAK_VALID);       // floor 0
    CEK(insertTeam(LT, team("T09", "X", "X", 13, 5.0f)) == INS_DATA_TIDAK_VALID);      // floor 13
    CEK(insertTeam(LT, team("T09", "X", "X", 10, -0.1f)) == INS_DATA_TIDAK_VALID);     // rating < 0
    CEK(insertTeam(LT, team("T09", "X", "X", 10, 10.1f)) == INS_DATA_TIDAK_VALID);     // rating > 10
    CEK(insertTeam(LT, team("T09", "X", "X", 10, std::nanf(""))) == INS_DATA_TIDAK_VALID); // NaN
    // Urutan cek: data tidak valid didahulukan walau ID duplikat (sama dengan insertKarakter)
    CEK(insertTeam(LT, team("T01", "", "X", 10, 5.0f)) == INS_DATA_TIDAK_VALID);
    CEK(hitungTeam(LT) == 3);                                               // input ditolak tidak menambah node

    destroyListTeam(LT);
    cout << "[LULUS] a insert team\n";
}

void testInsertKarakter() {   // spec b
    ListKarakter LK; createListKarakter(LK);

    CEK(insertKarakter(LK, kar("C01", "Xiangling", "Pyro", "Sub DPS", 4)) == INS_OK);
    CEK(insertKarakter(LK, kar("C19", "Kirara", "Dendro", "Support", 4)) == INS_OK);
    CEK(hitungKarakter(LK) == 2);
    CEK(LK.first->next->info.idKarakter == "C19");                          // insert LAST
    CEK(LK.first->next->next == nullptr);

    CEK(insertKarakter(LK, kar("C01", "Lain", "Pyro", "Support", 5)) == INS_ID_DUPLIKAT);
    CEK(insertKarakter(LK, kar("", "X", "Pyro", "Support", 5)) == INS_DATA_TIDAK_VALID);
    CEK(insertKarakter(LK, kar("C20", "", "Pyro", "Support", 5)) == INS_DATA_TIDAK_VALID);
    CEK(insertKarakter(LK, kar("C20", "X", "Api", "Support", 5)) == INS_DATA_TIDAK_VALID);    // elemen salah
    CEK(insertKarakter(LK, kar("C20", "X", "pyro", "Support", 5)) == INS_DATA_TIDAK_VALID);   // case-sensitive
    CEK(insertKarakter(LK, kar("C20", "X", "Pyro", "Tank", 5)) == INS_DATA_TIDAK_VALID);      // role salah
    CEK(insertKarakter(LK, kar("C20", "X", "Pyro", "Support", 3)) == INS_DATA_TIDAK_VALID);   // rarity 3
    CEK(insertKarakter(LK, kar("C20", "X", "Pyro", "Support", 6)) == INS_DATA_TIDAK_VALID);   // rarity 6
    CEK(insertKarakter(LK, kar("C01", "", "Pyro", "Support", 5)) == INS_DATA_TIDAK_VALID);    // urutan cek
    CEK(hitungKarakter(LK) == 2);

    destroyListKarakter(LK);
    cout << "[LULUS] b insert karakter\n";
}

void testFind(ListTeam &LT, ListKarakter &LK) {   // spec g, h, i
    adrTeam T01 = findTeam(LT, "T01");
    adrTeam T05 = findTeam(LT, "T05");
    CEK(T01 != nullptr && T01->info.namaTeam == "National");
    CEK(T05 != nullptr && T05->info.namaTeam == "Mono Geo");                // elemen terakhir
    CEK(findTeam(LT, "T99") == nullptr);
    CEK(findTeam(LT, "t01") == nullptr);                                     // case-sensitive
    cout << "[LULUS] g find team\n";

    adrKarakter C01 = findKarakter(LK, "C01");
    adrKarakter C03 = findKarakter(LK, "C03");
    adrKarakter C18 = findKarakter(LK, "C18");
    CEK(C01 != nullptr && C01->info.nama == "Xiangling");                    // elemen pertama
    CEK(C18 != nullptr && C18->info.nama == "Gorou");                        // elemen terakhir
    CEK(findKarakter(LK, "C99") == nullptr);
    CEK(findKarakter(LK, "c03") == nullptr);
    cout << "[LULUS] h find karakter\n";

    adrRelasi R = findRelasi(T01, C03);
    CEK(R != nullptr && R->child == C03);                                    // pointer child = alamat karakter
    CEK(findRelasi(T01, C18) == nullptr);                                    // Gorou belum di T01
    CEK(findRelasi(T05, C03) == nullptr);
    CEK(findRelasi(nullptr, C03) == nullptr);
    CEK(findRelasi(T01, nullptr) == nullptr);
    // M-to-N: node karakter yang SAMA ditunjuk relasi di 3 team (tidak disalin)
    CEK(findRelasi(findTeam(LT, "T02"), C03)->child == C03);
    CEK(findRelasi(findTeam(LT, "T04"), C03)->child == C03);
    cout << "[LULUS] i find relasi\n";
}

void testInsertRelasi(ListTeam &LT, ListKarakter &LK) {   // spec c
    adrTeam T01 = findTeam(LT, "T01");
    adrTeam T05 = findTeam(LT, "T05");
    CEK(countRelasiTeam(T01) == 4);
    CEK(countRelasiTeam(T05) == 3);
    CEK(urutanAnggota(T01) == "C01,C02,C03,C04");

    CEK(insertRelasi(LT, LK, "T99", "C01") == REL_TEAM_TIDAK_ADA);
    CEK(insertRelasi(LT, LK, "T05", "C99") == REL_KARAKTER_TIDAK_ADA);
    CEK(insertRelasi(LT, LK, "T02", "C03") == REL_DUPLIKAT);                 // Xingqiu sudah di T02
    CEK(insertRelasi(LT, LK, "T01", "C16") == REL_TEAM_PENUH);               // T01 sudah 4/4
    CEK(insertRelasi(LT, LK, "T01", "C01") == REL_DUPLIKAT);                 // duplikat dicek sebelum penuh
    CEK(countRelasiTeam(T01) == 4);                                          // tidak bertambah

    CEK(insertRelasi(LT, LK, "T05", "C18") == REL_OK);                       // Gorou: 3/4 -> 4/4
    CEK(countRelasiTeam(T05) == 4);
    CEK(urutanAnggota(T05) == "C14,C13,C15,C18");                            // masuk di slot terakhir
    CEK(insertRelasi(LT, LK, "T05", "C16") == REL_TEAM_PENUH);
    CEK(countRelasiTeam(T05) == 4);
    cout << "[LULUS] c insert relasi\n";
}

void testDeleteRelasi(ListTeam &LT, ListKarakter &LK) {   // spec f
    adrTeam T01 = findTeam(LT, "T01");
    adrTeam T02 = findTeam(LT, "T02");
    adrTeam T04 = findTeam(LT, "T04");
    adrKarakter C03 = findKarakter(LK, "C03");
    int jumlahKarakterAwal = hitungKarakter(LK);

    CEK(deleteRelasi(LT, LK, "T99", "C01") == REL_TEAM_TIDAK_ADA);
    CEK(deleteRelasi(LT, LK, "T01", "C99") == REL_KARAKTER_TIDAK_ADA);
    CEK(deleteRelasi(LT, LK, "T01", "C16") == REL_BUKAN_ANGGOTA);            // Fischl bukan anggota

    // FIRST: C01 dari T01
    CEK(deleteRelasi(LT, LK, "T01", "C01") == REL_OK);
    CEK(urutanAnggota(T01) == "C02,C03,C04");
    CEK(T01->firstRelasi->child->info.idKarakter == "C02");                  // head pindah

    // TENGAH: C03 (Xingqiu) dari T02 (slot 3 dari 4)
    CEK(deleteRelasi(LT, LK, "T02", "C03") == REL_OK);
    CEK(urutanAnggota(T02) == "C05,C06,C07");
    CEK(findRelasi(T02, C03) == nullptr);
    CEK(findRelasi(T01, C03) != nullptr);                                    // masih di team lain
    CEK(findRelasi(T04, C03) != nullptr);

    // LAST: C13 (Zhongli) dari T04
    CEK(deleteRelasi(LT, LK, "T04", "C13") == REL_OK);
    CEK(urutanAnggota(T04) == "C12,C03,C07");
    adrRelasi ekor = T04->firstRelasi;
    while (ekor->next != nullptr) ekor = ekor->next;
    CEK(ekor->child->info.idKarakter == "C07");                              // ekor baru, next == nullptr
    CEK(findRelasi(findTeam(LT, "T05"), findKarakter(LK, "C13")) != nullptr); // Zhongli masih di T05

    // Hapus lagi yang sama -> bukan anggota
    CEK(deleteRelasi(LT, LK, "T01", "C01") == REL_BUKAN_ANGGOTA);

    // SATU-SATUNYA anggota: kosongkan T01 sampai list relasi null
    CEK(deleteRelasi(LT, LK, "T01", "C03") == REL_OK);
    CEK(deleteRelasi(LT, LK, "T01", "C04") == REL_OK);
    CEK(countRelasiTeam(T01) == 1);
    CEK(deleteRelasi(LT, LK, "T01", "C02") == REL_OK);
    CEK(T01->firstRelasi == nullptr);
    CEK(countRelasiTeam(T01) == 0);

    // Karakter TIDAK ikut terhapus oleh delete relasi
    CEK(hitungKarakter(LK) == jumlahKarakterAwal);
    CEK(findKarakter(LK, "C01") != nullptr && findKarakter(LK, "C03") != nullptr);

    // Slot kosong bisa diisi lagi: T02 3/4 + Kirara (C19 demo input)
    CEK(insertKarakter(LK, kar("C19", "Kirara", "Dendro", "Support", 4)) == INS_OK);
    CEK(insertRelasi(LT, LK, "T02", "C19") == REL_OK);
    CEK(urutanAnggota(T02) == "C05,C06,C07,C19");
    CEK(insertRelasi(LT, LK, "T01", "C01") == REL_OK);                       // team kosong diisi lagi
    CEK(urutanAnggota(T01) == "C01");
    cout << "[LULUS] f delete relasi (first/tengah/last/satu-satunya)\n";
}

void testShow(const ListTeam &LT, const ListKarakter &LK) {   // spec j, k (data dummy murni)
    {
        TangkapCout t; showAllTeam(LT);
        string s = t.isi();
        CEK(s.find("Hu Tao Double Hydro") != string::npos);
        CEK(s.find("9.5") != string::npos);                                   // rating 1 desimal
        CEK(s.find("3/4") != string::npos);                                   // T05 Mono Geo
        CEK(s.find("T01") < s.find("T05"));                                   // urutan input
    }
    CEK(cout.precision() == 6 && !(cout.flags() & ios::fixed));               // format cout dipulihkan
    cout << "[LULUS] j show all team\n";
    {
        TangkapCout t; showAllKarakter(LK);
        string s = t.isi();
        CEK(s.find("Sangonomiya Kokomi") != string::npos);
        CEK(s.find("5*") != string::npos && s.find("4*") != string::npos);
        CEK(s.find("C01") < s.find("C18"));
    }
    cout << "[LULUS] k show all karakter\n";
}

int main() {
    cout << "=== Test Progress 1 (a b c f g h i j k) ===\n";
    testListKosong();
    testInsertTeam();
    testInsertKarakter();

    ListTeam LT; ListKarakter LK;
    createListTeam(LT); createListKarakter(LK);
    muatDummy(LT, LK);
    CEK(hitungTeam(LT) == 5 && hitungKarakter(LK) == 18);

    testShow(LT, LK);
    testFind(LT, LK);
    testInsertRelasi(LT, LK);
    testDeleteRelasi(LT, LK);

    destroyListTeam(LT);
    destroyListKarakter(LK);
    CEK(LT.first == nullptr && LK.first == nullptr);

    cout << "\nSEMUA TEST LULUS (" << g_lulus << " assert).\n";
    return 0;
}
