// main.cpp
// Menu console Sistem Pengelolaan Komposisi Tim dan Karakter Genshin Impact (MLL Tipe A).
// Kelompok 13. Dikerjakan bersama (Abdullah & Andhika).
// Status: Progress 2 -> semua spec aktif kecuali n, p, s (Progress 3, ditandai "belum tersedia").

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "mll_types.h"
#include "team.h"
#include "karakter.h"

using namespace std;

// ===================== Input aman =====================
// Semua input dibaca per BARIS (getline), lalu di-parse. Tidak ada sisa '\n' di buffer,
// dan input campuran seperti "4.5", "12abc", "9,5" ditolak utuh (bukan dipotong diam-diam).

// true setelah stdin habis (EOF: Ctrl+Z di Windows / input redirect habis).
// Begitu true, semua pembaca langsung kembali dan menu keluar ke main -> dealokasi rapi.
bool g_inputHabis = false;

// Buang spasi/tab/CR di awal dan akhir (cegah " T01 " dianggap ID berbeda dari "T01").
string trim(const string &s) {
    const string spasi = " \t\r\n";
    size_t awal = s.find_first_not_of(spasi);
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(spasi);
    return s.substr(awal, akhir - awal + 1);
}

// Baca satu baris mentah lalu trim. Mengembalikan false jika stdin habis.
bool bacaBaris(const string &prompt, string &hasil) {
    if (g_inputHabis) return false;
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        g_inputHabis = true;
        cout << "\n  [INFO] Input berakhir (EOF). Program ditutup.\n";
        return false;
    }
    hasil = trim(s);
    return true;
}

// Baca bilangan bulat; ulangi sampai SELURUH baris berupa satu bilangan bulat.
// Saat EOF mengembalikan 0 (= "Kembali"/"Keluar" di semua menu).
int bacaInt(const string &prompt) {
    string s;
    while (bacaBaris(prompt, s)) {
        istringstream ss(s);
        int x;
        char sisa;
        if (ss >> x && !(ss >> sisa)) return x;   // ada angka DAN tidak ada karakter sisa
        cout << "  [ERROR] Input harus bilangan bulat.\n";
    }
    return 0;
}

// Baca bilangan real dengan aturan yang sama (desimal pakai titik, contoh 8.5).
float bacaFloat(const string &prompt) {
    string s;
    while (bacaBaris(prompt, s)) {
        istringstream ss(s);
        float x;
        char sisa;
        if (ss >> x && !(ss >> sisa)) return x;
        cout << "  [ERROR] Input harus angka, desimal pakai titik (contoh 8.5).\n";
    }
    return 0.0f;
}

// Baca satu baris teks (boleh berisi spasi, mis. "Raiden Shogun"), sudah di-trim.
string bacaLine(const string &prompt) {
    string s;
    bacaBaris(prompt, s);
    return s;
}

// Pilih salah satu opsi dari daftar bernomor (menghindari salah ketik elemen/role).
// Saat EOF mengembalikan "" (pemanggil memeriksa g_inputHabis).
string pilihOpsi(const string &judul, const string opsi[], int n) {
    cout << judul << "\n";
    for (int i = 0; i < n; i++) cout << "    [" << (i + 1) << "] " << opsi[i] << "\n";
    int p = bacaInt("  Pilih > ");
    while (!g_inputHabis && (p < 1 || p > n)) {
        cout << "  [ERROR] Pilihan 1.." << n << ".\n";
        p = bacaInt("  Pilih > ");
    }
    if (g_inputHabis) return "";
    return opsi[p - 1];
}

void pilihanTidakAda(int maks) {
    cout << "  [ERROR] Pilihan tidak tersedia (0.." << maks << ").\n";
}

void tungguEnter() {
    string tmp;
    bacaBaris("\nTekan Enter untuk lanjut...", tmp);
}

// Konfirmasi sebelum hapus. Hanya menerima y/n; saat EOF dianggap "tidak" supaya data tidak terhapus.
bool konfirmasi(const string &prompt) {
    string s;
    while (bacaBaris(prompt + " (y/n): ", s)) {
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "  [ERROR] Ketik y atau n.\n";
    }
    return false;
}

void belumTersedia(const string &spec) {
    cout << "  [INFO] Spec " << spec << " belum tersedia, akan hadir di Progress 3.\n";
}

// ===================== Pesan status =====================

void cetakStatusInsert(StatusInsert s, const string &objek) {
    switch (s) {
        case INS_OK:               cout << "  [OK] " << objek << " berhasil ditambahkan.\n"; break;
        case INS_ID_DUPLIKAT:      cout << "  [ERROR] ID " << objek << " sudah dipakai.\n"; break;
        case INS_DATA_TIDAK_VALID: cout << "  [ERROR] Data " << objek << " tidak valid.\n"; break;
    }
}

void cetakStatusRelasi(StatusRelasi s) {
    switch (s) {
        case REL_OK:                      cout << "  [OK] Berhasil.\n"; break;
        case REL_TEAM_TIDAK_ADA:          cout << "  [ERROR] Team tidak ditemukan.\n"; break;
        case REL_KARAKTER_TIDAK_ADA:      cout << "  [ERROR] Karakter tidak ditemukan.\n"; break;
        case REL_DUPLIKAT:                cout << "  [ERROR] Karakter sudah ada di team ini.\n"; break;
        case REL_TEAM_PENUH:              cout << "  [ERROR] Team penuh (" << MAX_ANGGOTA << "/" << MAX_ANGGOTA << ").\n"; break;
        case REL_BUKAN_ANGGOTA:           cout << "  [ERROR] Karakter bukan anggota team ini.\n"; break;
        case REL_KARAKTER_SAMA:           cout << "  [ERROR] Karakter lama dan baru sama.\n"; break;
        case REL_KARAKTER_BARU_TIDAK_ADA: cout << "  [ERROR] Karakter baru tidak ditemukan.\n"; break;
    }
}

// ===================== Data dummy =====================

void muatDataDummy(ListTeam &LT, ListKarakter &LK) {
    infoKarakter K[] = {
        {"C01", "Xiangling",          "Pyro",    "Sub DPS",  4},
        {"C02", "Bennett",            "Pyro",    "Support",  4},
        {"C03", "Xingqiu",            "Hydro",   "Sub DPS",  4},
        {"C04", "Chongyun",           "Cryo",    "Sub DPS",  4},
        {"C05", "Nahida",             "Dendro",  "Sub DPS",  5},
        {"C06", "Raiden Shogun",      "Electro", "Main DPS", 5},
        {"C07", "Yelan",              "Hydro",   "Sub DPS",  5},
        {"C08", "Kamisato Ayaka",     "Cryo",    "Main DPS", 5},
        {"C09", "Shenhe",             "Cryo",    "Support",  5},
        {"C10", "Kaedehara Kazuha",   "Anemo",   "Support",  5},
        {"C11", "Sangonomiya Kokomi", "Hydro",   "Healer",   5},
        {"C12", "Hu Tao",             "Pyro",    "Main DPS", 5},
        {"C13", "Zhongli",            "Geo",     "Support",  5},
        {"C14", "Noelle",             "Geo",     "Main DPS", 4},
        {"C15", "Albedo",             "Geo",     "Sub DPS",  5},
        {"C16", "Fischl",             "Electro", "Sub DPS",  4},
        {"C17", "Furina",             "Hydro",   "Sub DPS",  5},
        {"C18", "Gorou",              "Geo",     "Support",  4}
    };
    int nK = sizeof(K) / sizeof(K[0]);
    for (int i = 0; i < nK; i++) insertKarakter(LK, K[i]);

    infoTeam T[] = {
        {"T01", "National",            "National",   12, 9.0f},
        {"T02", "Hyperbloom",          "Hyperbloom", 12, 9.5f},
        {"T03", "Freeze Ayaka",        "Freeze",     12, 9.2f},
        {"T04", "Hu Tao Double Hydro", "Vaporize",   12, 9.3f},
        {"T05", "Mono Geo",            "Mono Geo",   11, 8.0f}
    };
    int nT = sizeof(T) / sizeof(T[0]);
    for (int i = 0; i < nT; i++) insertTeam(LT, T[i]);

    // Relasi: {idTeam, idKarakter}. Xingqiu (C03) di 3 team, Zhongli (C13) di 2 team.
    string R[][2] = {
        {"T01", "C01"}, {"T01", "C02"}, {"T01", "C03"}, {"T01", "C04"},
        {"T02", "C05"}, {"T02", "C06"}, {"T02", "C03"}, {"T02", "C07"},
        {"T03", "C08"}, {"T03", "C09"}, {"T03", "C10"}, {"T03", "C11"},
        {"T04", "C12"}, {"T04", "C03"}, {"T04", "C07"}, {"T04", "C13"},
        {"T05", "C14"}, {"T05", "C13"}, {"T05", "C15"}
    };
    int nR = sizeof(R) / sizeof(R[0]);
    for (int i = 0; i < nR; i++) insertRelasi(LT, LK, R[i][0], R[i][1]);
}

// ===================== S1 Kelola Team =====================

void menuTeam(ListTeam &LT) {
    int p;
    do {
        cout << "\n=== KELOLA TEAM ===\n"
             << "[1] Tambah team (a)\n[2] Hapus team (d)\n[3] Cari team (g)\n[4] Tampil semua team (j)\n[0] Kembali\n";
        p = bacaInt("Pilih > ");
        if (p == 1) {
            infoTeam X;
            X.idTeam      = bacaLine("  ID Team      : ");
            X.namaTeam    = bacaLine("  Nama Team    : ");
            X.archetype   = bacaLine("  Archetype    : ");
            X.targetFloor = bacaInt ("  Target Floor (1..12): ");
            X.rating      = bacaFloat("  Rating (0.0..10.0): ");
            if (g_inputHabis) break;   // EOF di tengah form: jangan insert data setengah jadi
            cetakStatusInsert(insertTeam(LT, X), "team");
        } else if (p == 2) {
            string id = bacaLine("  ID Team: ");
            if (g_inputHabis) break;
            adrTeam P = findTeam(LT, id);
            if (P == nullptr) {
                cout << "  [ERROR] Team " << id << " tidak ditemukan.\n";
            } else {
                cout << "  Team " << P->info.idTeam << " (" << P->info.namaTeam << ") akan dihapus, "
                     << countRelasiTeam(P) << " relasi ikut terhapus. Data karakter tetap ada.\n";
                if (konfirmasi("  Lanjut hapus?")) {
                    deleteTeam(LT, id);      // P tidak boleh dipakai lagi setelah ini
                    cout << "  [OK] Team " << id << " berhasil dihapus.\n";
                } else {
                    cout << "  [BATAL] Team tidak dihapus.\n";
                }
            }
        } else if (p == 3) {
            string id = bacaLine("  ID Team: ");
            adrTeam P = findTeam(LT, id);
            if (P == nullptr) {
                cout << "  [ERROR] Team " << id << " tidak ditemukan.\n";
            } else {
                ios::fmtflags flagLama = cout.flags();
                streamsize presisiLama = cout.precision();
                cout << "  Ditemukan: " << P->info.idTeam << " | " << P->info.namaTeam
                     << " | " << P->info.archetype << " | Floor " << P->info.targetFloor
                     << " | Rating " << fixed << setprecision(1) << P->info.rating << " | Anggota "
                     << countRelasiTeam(P) << "/" << MAX_ANGGOTA << "\n";
                cout.flags(flagLama);
                cout.precision(presisiLama);
            }
        } else if (p == 4) {
            showAllTeam(LT);
        } else if (p != 0) {
            pilihanTidakAda(4);
        }
        if (p != 0) tungguEnter();
    } while (p != 0);
}

// ===================== S2 Kelola Karakter =====================

void menuKarakter(ListKarakter &LK, ListTeam &LT) {
    const string ELEMEN[] = {"Pyro", "Hydro", "Electro", "Cryo", "Anemo", "Geo", "Dendro"};
    const string ROLE[]   = {"Main DPS", "Sub DPS", "Support", "Healer"};
    int p;
    do {
        cout << "\n=== KELOLA KARAKTER ===\n"
             << "[1] Tambah karakter (b)\n[2] Hapus karakter (e)\n[3] Cari karakter (h)\n[4] Tampil semua karakter (k)\n[0] Kembali\n";
        p = bacaInt("Pilih > ");
        if (p == 1) {
            infoKarakter X;
            X.idKarakter = bacaLine("  ID Karakter : ");
            X.nama       = bacaLine("  Nama        : ");
            X.elemen     = pilihOpsi("  Elemen:", ELEMEN, 7);
            X.role       = pilihOpsi("  Role:", ROLE, 4);
            X.rarity     = bacaInt("  Rarity (4/5): ");
            if (g_inputHabis) break;   // EOF di tengah form: jangan insert data setengah jadi
            cetakStatusInsert(insertKarakter(LK, X), "karakter");
        } else if (p == 2) {
            string id = bacaLine("  ID Karakter: ");
            if (g_inputHabis) break;
            adrKarakter C = findKarakter(LK, id);
            if (C == nullptr) {
                cout << "  [ERROR] Karakter " << id << " tidak ditemukan.\n";
            } else {
                cout << "  Karakter " << C->info.idKarakter << " (" << C->info.nama << ") akan dihapus, "
                     << countRelasiKarakter(LT, C) << " relasi ikut terhapus. Data team tetap ada.\n";
                if (konfirmasi("  Lanjut hapus?")) {
                    deleteKarakter(LK, LT, id);   // C tidak boleh dipakai lagi setelah ini
                    cout << "  [OK] Karakter " << id << " berhasil dihapus.\n";
                } else {
                    cout << "  [BATAL] Karakter tidak dihapus.\n";
                }
            }
        } else if (p == 3) {
            string id = bacaLine("  ID Karakter: ");
            adrKarakter C = findKarakter(LK, id);
            if (C == nullptr) {
                cout << "  [ERROR] Karakter " << id << " tidak ditemukan.\n";
            } else {
                cout << "  Ditemukan: " << C->info.idKarakter << " | " << C->info.nama
                     << " | " << C->info.elemen << " | " << C->info.role
                     << " | " << C->info.rarity << "*\n";
            }
        } else if (p == 4) {
            showAllKarakter(LK);
        } else if (p != 0) {
            pilihanTidakAda(4);
        }
        if (p != 0) tungguEnter();
    } while (p != 0);
}

// ===================== S3 Komposisi Tim =====================

void menuKomposisi(ListTeam &LT, ListKarakter &LK) {
    int p;
    do {
        cout << "\n=== KOMPOSISI TIM ===\n"
             << "[1] Tambah karakter ke team (c)\n[2] Keluarkan karakter dari team (f)\n"
             << "[3] Cek karakter di team (i)\n[4] Tampil anggota team (l)\n[5] Ganti karakter (s)\n[0] Kembali\n";
        p = bacaInt("Pilih > ");
        if (p == 1) {
            string t = bacaLine("  ID Team     : ");
            string k = bacaLine("  ID Karakter : ");
            cetakStatusRelasi(insertRelasi(LT, LK, t, k));
        } else if (p == 2) {
            string t = bacaLine("  ID Team     : ");
            string k = bacaLine("  ID Karakter : ");
            cetakStatusRelasi(deleteRelasi(LT, LK, t, k));
        } else if (p == 3) {
            string t = bacaLine("  ID Team     : ");
            string k = bacaLine("  ID Karakter : ");
            adrTeam P = findTeam(LT, t);
            adrKarakter C = findKarakter(LK, k);
            if (P == nullptr)      cetakStatusRelasi(REL_TEAM_TIDAK_ADA);
            else if (C == nullptr) cetakStatusRelasi(REL_KARAKTER_TIDAK_ADA);
            else if (findRelasi(P, C) != nullptr)
                cout << "  [YA] " << C->info.nama << " adalah anggota " << P->info.namaTeam << ".\n";
            else
                cout << "  [TIDAK] " << C->info.nama << " bukan anggota " << P->info.namaTeam << ".\n";
        } else if (p == 4) {
            string t = bacaLine("  ID Team     : ");
            if (g_inputHabis) break;
            if (!showKarakterDariTeam(LT, t)) cetakStatusRelasi(REL_TEAM_TIDAK_ADA);
        } else if (p == 5) {
            belumTersedia("s");
        } else if (p != 0) {
            pilihanTidakAda(5);
        }
        if (p != 0) tungguEnter();
    } while (p != 0);
}

// ===================== S4 Laporan =====================

void menuLaporan(const ListTeam &LT, const ListKarakter &LK) {
    int p;
    do {
        cout << "\n=== LAPORAN & STATISTIK ===\n"
             << "[1] Team + karakter (m)\n[2] Karakter + team (n)\n[3] Team pemakai karakter X (o)\n"
             << "[4] Jumlah anggota tiap team (p)\n[5] Jumlah team karakter X (q)\n[6] Karakter belum dipakai (r)\n[0] Kembali\n";
        p = bacaInt("Pilih > ");
        if (p == 1) {
            showTeamDanKarakter(LT);
        } else if (p == 2) {
            belumTersedia("n");
        } else if (p == 3) {
            string k = bacaLine("  ID Karakter : ");
            if (g_inputHabis) break;
            if (!showTeamDariKarakter(LK, LT, k)) cetakStatusRelasi(REL_KARAKTER_TIDAK_ADA);
        } else if (p == 4) {
            belumTersedia("p");
        } else if (p == 5) {
            string k = bacaLine("  ID Karakter : ");
            if (g_inputHabis) break;
            adrKarakter C = findKarakter(LK, k);
            if (C == nullptr) {
                cetakStatusRelasi(REL_KARAKTER_TIDAK_ADA);
            } else {
                cout << "  " << C->info.nama << " dipakai di " << countRelasiKarakter(LT, C) << " team.\n";
            }
        } else if (p == 6) {
            cout << "Karakter yang belum dipakai: " << countKarakterTanpaRelasi(LK, LT) << "\n";
            showKarakterTanpaRelasi(LK, LT);
        } else if (p != 0) {
            pilihanTidakAda(6);
        }
        if (p != 0) tungguEnter();
    } while (p != 0);
}

// ===================== Main =====================

int main() {
    ListTeam LT;
    ListKarakter LK;
    createListTeam(LT);
    createListKarakter(LK);
    muatDataDummy(LT, LK);

    int p;
    do {
        cout << "\n==============================================\n"
             << " SISTEM KOMPOSISI TIM GENSHIN (MLL Tipe A)\n"
             << "==============================================\n"
             << "[1] Kelola Team\n[2] Kelola Karakter\n[3] Komposisi Tim\n[4] Laporan & Statistik\n[0] Keluar\n";
        p = bacaInt("Pilih menu > ");
        switch (p) {
            case 1: menuTeam(LT); break;
            case 2: menuKarakter(LK, LT); break;
            case 3: menuKomposisi(LT, LK); break;
            case 4: menuLaporan(LT, LK); break;
            case 0: break;
            default: pilihanTidakAda(4);
        }
    } while (p != 0);

    // Urutan dealokasi: relasi & team dulu, baru karakter (tidak ada relasi yang menunjuk karakter terhapus).
    destroyListTeam(LT);
    destroyListKarakter(LK);
    cout << "Semua memori dibebaskan. Sampai jumpa!\n";
    return 0;
}
