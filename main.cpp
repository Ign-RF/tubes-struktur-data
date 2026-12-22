#include <iostream>
#include <limits>
#include <string>
#include "mll.h"

using namespace std;

// Helper membaca satu baris teks (mendukung spasi, menolak input kosong)
string bacaTeks(const string &prompt) {
    string input;
    while (true) {
        cout << prompt;
        if (!getline(cin, input)) return "";
        size_t awal = input.find_first_not_of(" \t\r\n");
        if (awal != string::npos) {
            return input.substr(awal, input.find_last_not_of(" \t\r\n") - awal + 1);
        }
        cout << "Input tidak boleh kosong. Silakan ulangi." << endl;
    }
}

// Helper membaca integer yang aman terhadap input non-angka
int bacaAngka(const string &prompt, int batasMin) {
    int nilai;
    while (true) {
        cout << prompt;
        if (cin >> nilai && nilai >= batasMin) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "Masukkan angka valid (>= " << batasMin << ")." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void muatDataContoh(ListParent &LP, ListChild &LC) {
    InfoPlaylist daftarPlaylist[] = {
        {"PL01", "Chill Coding", 0},
        {"PL02", "Semangat Pagi", 0},
        {"PL03", "Nostalgia 2000an", 0}
    };
    for (const auto &p : daftarPlaylist) {
        if (!findParent(LP, p.idPlaylist)) insertLastParent(LP, createElmParent(p));
    }

    InfoLagu daftarLagu[] = {
        {"LG01", "Lofi Rain", "Nujabes", 215},
        {"LG02", "Laskar Pelangi", "Nidji", 230},
        {"LG03", "Dan", "Sheila On 7", 286},
        {"LG04", "Hati-Hati di Jalan", "Tulus", 242},
        {"LG05", "Midnight City", "M83", 243}
    };
    for (const auto &l : daftarLagu) {
        if (!findChild(LC, l.idLagu)) insertLastChild(LC, createElmChild(l));
    }

    // Relasi M ke N (LG05 sengaja dibiarkan tanpa relasi untuk demo poin r)
    insertRelasi(LP, LC, "PL01", "LG01");
    insertRelasi(LP, LC, "PL01", "LG04");
    insertRelasi(LP, LC, "PL02", "LG02");
    insertRelasi(LP, LC, "PL02", "LG04"); // LG04 ada di PL01 dan PL02
    insertRelasi(LP, LC, "PL03", "LG03");
    insertRelasi(LP, LC, "PL03", "LG02"); // LG02 ada di PL02 dan PL03

    cout << "Data contoh berhasil dimuat (3 Playlist, 5 Lagu, 6 Relasi)." << endl;
    cout << "Catatan: LG05 sengaja belum masuk playlist agar bisa menguji poin (r)." << endl;
}

void tampilkanMenu() {
    cout << "\n============================================================" << endl;
    cout << "  TUBES MLL TIPE A - MANAJEMEN PLAYLIST DAN LAGU " << endl;
    cout << "============================================================" << endl;
    cout << " 1. [a] Tambah Playlist (Insert Parent)" << endl;
    cout << " 2. [b] Tambah Lagu (Insert Child)" << endl;
    cout << " 3. [c] Tambah Lagu ke Playlist (Insert Relasi)" << endl;
    cout << " 4. [d] Hapus Playlist (Delete Parent)" << endl;
    cout << " 5. [e] Hapus Lagu (Delete Child)" << endl;
    cout << " 6. [f] Hapus Lagu dari Playlist (Delete Relasi)" << endl;
    cout << " 7. [g] Cari Playlist (Find Parent)" << endl;
    cout << " 8. [h] Cari Lagu (Find Child)" << endl;
    cout << " 9. [i] Cek Lagu di Playlist (Find Relasi)" << endl;
    cout << "10. [j] Tampilkan Semua Playlist (Show All Parent)" << endl;
    cout << "11. [k] Tampilkan Semua Lagu (Show All Child)" << endl;
    cout << "12. [l] Tampilkan Lagu dari Playlist Tertentu" << endl;
    cout << "13. [m] Tampilkan Semua Playlist beserta Lagunya" << endl;
    cout << "14. [n] Tampilkan Semua Lagu beserta Playlist-nya" << endl;
    cout << "15. [o] Tampilkan Playlist yang Memuat Lagu Tertentu" << endl;
    cout << "16. [p] Hitung Jumlah Lagu per Playlist (Setiap Parent)" << endl;
    cout << "17. [q] Hitung Jumlah Playlist dari Lagu Tertentu" << endl;
    cout << "18. [r] Hitung Lagu yang Belum Punya Playlist" << endl;
    cout << "19. [s] Edit Relasi (Ganti Lagu pada Playlist Tertentu)" << endl;
    cout << "20.     Muat Data Contoh (Untuk Demo Cepat)" << endl;
    cout << "21.     Putar Playlist (Loop Playlist dari Awal)" << endl;
    cout << "22.     Putar Lagu (Loop Lagu Sendiri)" << endl;
    cout << "23.     Tampilkan Playlist & Lagu Mundur (DLL prev)" << endl;
    cout << " 0.     Keluar" << endl;
    cout << "============================================================" << endl;
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan;
    do {
        tampilkanMenu();
        pilihan = bacaAngka("Pilih menu (0-23): ", 0);
        cout << endl;

        switch (pilihan) {
            case 1: {
                InfoPlaylist data;
                data.idPlaylist = bacaTeks("ID Playlist (misal PL01): ");
                if (findParent(LP, data.idPlaylist)) {
                    cout << "Gagal: ID Playlist '" << data.idPlaylist << "' sudah ada." << endl;
                    break;
                }
                data.namaPlaylist = bacaTeks("Nama Playlist: ");
                data.totalDurasi = 0; // otomatis bertambah saat lagu ditambahkan
                insertLastParent(LP, createElmParent(data));
                cout << "Playlist berhasil ditambahkan (Total durasi awal: 0:00)." << endl;
                break;
            }
            case 2: {
                InfoLagu data;
                data.idLagu = bacaTeks("ID Lagu (misal LG01): ");
                if (findChild(LC, data.idLagu)) {
                    cout << "Gagal: ID Lagu '" << data.idLagu << "' sudah ada." << endl;
                    break;
                }
                data.judul = bacaTeks("Judul Lagu: ");
                data.artis = bacaTeks("Nama Artis: ");
                data.durasiDetik = bacaAngka("Durasi (dalam detik): ", 1);
                insertLastChild(LC, createElmChild(data));
                cout << "Lagu berhasil ditambahkan." << endl;
                break;
            }
            case 3: {
                string idPL = bacaTeks("ID Playlist: ");
                string idLG = bacaTeks("ID Lagu yang ditambahkan: ");
                static const char *msg[] = {
                    "Relasi berhasil ditambahkan.",
                    "Gagal: Playlist tidak ditemukan.",
                    "Gagal: Lagu tidak ditemukan.",
                    "Gagal: Lagu tersebut sudah ada di dalam Playlist ini."
                };
                int status = insertRelasi(LP, LC, idPL, idLG);
                cout << msg[(status >= 0 && status < 4) ? status : 3] << endl;
                break;
            }
            case 4: {
                string idPL = bacaTeks("ID Playlist yang akan dihapus: ");
                cout << (deleteParentById(LP, idPL)
                    ? "Playlist '" + idPL + "' beserta seluruh relasinya berhasil dihapus."
                    : "Playlist '" + idPL + "' tidak ditemukan.") << endl;
                break;
            }
            case 5: {
                string idLG = bacaTeks("ID Lagu yang akan dihapus: ");
                cout << (deleteChildById(LP, LC, idLG)
                    ? "Lagu '" + idLG + "' dan semua relasinya berhasil dihapus."
                    : "Lagu '" + idLG + "' tidak ditemukan.") << endl;
                break;
            }
            case 6: {
                string idPL = bacaTeks("ID Playlist: ");
                string idLG = bacaTeks("ID Lagu yang dihapus dari playlist: ");
                static const char *msg[] = {
                    "Relasi berhasil dihapus.",
                    "Gagal: Playlist tidak ditemukan.",
                    "Gagal: Lagu tidak ditemukan.",
                    "Gagal: Lagu tersebut tidak ada di playlist ini."
                };
                int status = deleteRelasi(LP, LC, idPL, idLG);
                cout << msg[(status >= 0 && status < 4) ? status : 3] << endl;
                break;
            }
            case 7: {
                string idPL = bacaTeks("ID Playlist yang dicari: ");
                adrParent P = findParent(LP, idPL);
                if (P) {
                    cout << "Ditemukan: ";
                    printParent(P);
                    cout << endl;
                } else {
                    cout << "Playlist '" << idPL << "' tidak ditemukan." << endl;
                }
                break;
            }
            case 8: {
                string idLG = bacaTeks("ID Lagu yang dicari: ");
                adrChild C = findChild(LC, idLG);
                if (C) {
                    cout << "Ditemukan: ";
                    printChild(C);
                    cout << endl;
                } else {
                    cout << "Lagu '" << idLG << "' tidak ditemukan." << endl;
                }
                break;
            }
            case 9: {
                string idPL = bacaTeks("ID Playlist: ");
                string idLG = bacaTeks("ID Lagu: ");
                if (findRelasiById(LP, LC, idPL, idLG)) {
                    cout << "Relasi DITEMUKAN: Lagu '" << idLG
                         << "' ada di dalam Playlist '" << idPL << "'." << endl;
                } else {
                    cout << "Relasi TIDAK ditemukan." << endl;
                }
                break;
            }
            case 10: showAllParent(LP); break;
            case 11: showAllChild(LC); break;
            case 12: showChildOfParent(LP, bacaTeks("ID Playlist: ")); break;
            case 13: showAllParentWithChild(LP); break;
            case 14: showAllChildWithParent(LP, LC); break;
            case 15: showParentOfChild(LP, LC, bacaTeks("ID Lagu: ")); break;
            case 16: showCountRelasiAllParent(LP); break;
            case 17: {
                string idLG = bacaTeks("ID Lagu: ");
                adrChild C = findChild(LC, idLG);
                if (!C) {
                    cout << "Lagu '" << idLG << "' tidak ditemukan." << endl;
                } else {
                    cout << "Lagu [" << C->info.idLagu << "] " << C->info.judul
                         << " terdapat pada " << countRelasiChild(LP, C) << " playlist." << endl;
                }
                break;
            }
            case 18: {
                int jumlah = countChildTanpaRelasi(LP, LC);
                cout << "Jumlah lagu yang belum masuk playlist manapun: " << jumlah << " lagu." << endl;
                if (jumlah > 0) showChildTanpaRelasi(LP, LC);
                break;
            }
            case 19: {
                string idPL = bacaTeks("ID Playlist: ");
                string idLama = bacaTeks("ID Lagu lama yang diganti: ");
                string idBaru = bacaTeks("ID Lagu baru pengganti: ");
                static const char *msg[] = {
                    "",
                    "Gagal: Playlist tidak ditemukan.",
                    "Gagal: Lagu lama tidak ditemukan.",
                    "Gagal: Lagu baru tidak ditemukan.",
                    "Gagal: Lagu lama tidak berelasi dengan playlist ini.",
                    "Gagal: Lagu baru sudah ada di dalam playlist ini."
                };
                int status = editRelasi(LP, LC, idPL, idLama, idBaru);
                if (status == 0) {
                    cout << "Relasi berhasil diubah: '" << idLama << "' diganti menjadi '" << idBaru << "'." << endl;
                } else {
                    cout << msg[(status >= 1 && status < 6) ? status : 5] << endl;
                }
                break;
            }
            case 20: muatDataContoh(LP, LC); break;
            case 21: {
                string idPL = bacaTeks("ID Playlist yang ingin diputar loop: ");
                simulasiLoopPlaylist(LP, idPL, bacaAngka("Jumlah putaran loop playlist (>= 1): ", 1));
                break;
            }
            case 22: {
                string idLG = bacaTeks("ID Lagu yang ingin di-loop: ");
                simulasiLoopLagu(LC, idLG, bacaAngka("Jumlah pengulangan lagu (>= 1): ", 1));
                break;
            }
            case 23:
                showAllParentBackward(LP);
                cout << endl;
                showAllChildBackward(LC);
                break;
            case 0:
                cout << "Membersihkan memori dan keluar program..." << endl;
                break;
            default:
                cout << "Pilihan tidak valid (0-23)." << endl;
        }
    } while (pilihan != 0);

    clearAllData(LP, LC);
    return 0;
}
