#include "mll.h"

adrRelasi createElmRelasi(adrChild C) {
    return new ElmRelasi{C, nullptr};
}

void deleteAllRelasiOfParent(adrParent P) {
    if (!P) return;
    while (P->firstRelasi) {
        adrRelasi hapus = P->firstRelasi;
        P->firstRelasi = hapus->next;
        delete hapus;
    }
}

// Helper internal: menyambungkan node relasi di akhir sub-list parent
static void insertLastRelasiNode(adrParent P, adrRelasi R) {
    if (!P || !R) return;
    if (!P->firstRelasi) {
        P->firstRelasi = R;
        return;
    }
    adrRelasi Q = P->firstRelasi;
    while (Q->next) Q = Q->next;
    Q->next = R;
}

// Helper bersama [e]/[f]: hapus 1 node relasi parent->child & kurangi totalDurasi
bool removeRelasiFromParent(adrParent P, adrChild C) {
    if (!P || !C) return false;
    adrRelasi R = P->firstRelasi, prev = nullptr;
    while (R && R->child != C) {
        prev = R;
        R = R->next;
    }
    if (!R) return false;

    if (!prev) P->firstRelasi = R->next;
    else prev->next = R->next;
    delete R;

    P->info.totalDurasi -= C->info.durasiDetik;
    if (P->info.totalDurasi < 0) P->info.totalDurasi = 0;
    return true;
}

// Helper cetak daftar relasi milik 1 parent dan daftar parent milik 1 child
static void printRelasiOfParent(adrParent P, const char *indent, const char *emptyMsg) {
    if (!P->firstRelasi) {
        cout << emptyMsg << endl;
        return;
    }
    int no = 1;
    for (adrRelasi R = P->firstRelasi; R; R = R->next, no++) {
        cout << indent << no << ". ";
        printChild(R->child);
        cout << endl;
    }
}

static void printParentsOfChild(ListParent LP, adrChild C, const char *indent, const char *emptyMsg) {
    int no = 1;
    for (adrParent P = LP.first; P; P = P->next) {
        if (findRelasi(P, C)) {
            cout << indent << no++ << ". ";
            printParent(P);
            cout << endl;
        }
    }
    if (no == 1) cout << emptyMsg << endl;
}

// [c] Insert element relation - PIC: Ignasius Rian Febriano
// Return: 0 = sukses, 1 = parent tidak ada, 2 = child tidak ada, 3 = relasi sudah ada
int insertRelasi(ListParent &LP, ListChild LC, string idPlaylist, string idLagu) {
    adrParent P = findParent(LP, idPlaylist);
    if (!P) return 1;
    adrChild C = findChild(LC, idLagu);
    if (!C) return 2;
    if (findRelasi(P, C)) return 3;

    insertLastRelasiNode(P, createElmRelasi(C));
    P->info.totalDurasi += C->info.durasiDetik;
    return 0;
}

// [f] Delete element relation - PIC: Nicky Arvin
// Return: 0 = sukses, 1 = parent tidak ada, 2 = child tidak ada, 3 = relasi tidak ditemukan
int deleteRelasi(ListParent &LP, ListChild LC, string idPlaylist, string idLagu) {
    adrParent P = findParent(LP, idPlaylist);
    if (!P) return 1;
    adrChild C = findChild(LC, idLagu);
    if (!C) return 2;
    return removeRelasiFromParent(P, C) ? 0 : 3;
}

// [i] Find element relation (level pointer) - PIC: Ignasius Rian Febriano
adrRelasi findRelasi(adrParent P, adrChild C) {
    if (!P || !C) return nullptr;
    for (adrRelasi R = P->firstRelasi; R; R = R->next) {
        if (R->child == C) return R;
    }
    return nullptr;
}

// [i] Find element relation berdasarkan ID - PIC: Ignasius Rian Febriano
adrRelasi findRelasiById(ListParent LP, ListChild LC, string idPlaylist, string idLagu) {
    return findRelasi(findParent(LP, idPlaylist), findChild(LC, idLagu));
}

// [l] Show data child dari parent tertentu - PIC: Ignasius Rian Febriano
void showChildOfParent(ListParent LP, string idPlaylist) {
    adrParent P = findParent(LP, idPlaylist);
    if (!P) {
        cout << "Playlist dengan ID '" << idPlaylist << "' tidak ditemukan." << endl;
        return;
    }
    cout << "Playlist: ";
    printParent(P);
    cout << endl;
    printRelasiOfParent(P, "  ", "  -> Belum memiliki lagu.");
}

// [m] Show setiap data parent beserta data child yang berelasi dengannya - PIC: Ignasius Rian Febriano
void showAllParentWithChild(ListParent LP) {
    if (!LP.first) {
        cout << "List Playlist masih kosong." << endl;
        return;
    }
    cout << "=== PLAYLIST BESERTA LAGU DI DALAMNYA ===" << endl;
    for (adrParent P = LP.first; P; P = P->next) {
        cout << "\n";
        printParent(P);
        cout << endl;
        printRelasiOfParent(P, "   ", "   (Belum ada lagu)");
    }
}

// [n] (Bobot 10): Show data child beserta data parent yang masing-masing child miliki - PIC: Nicky Arvin
void showAllChildWithParent(ListParent LP, ListChild LC) {
    if (!LC.first) {
        cout << "List Lagu masih kosong." << endl;
        return;
    }
    cout << "=== LAGU BESERTA PLAYLIST YANG MEMUATNYA ===" << endl;
    for (adrChild C = LC.first; C; C = C->next) {
        cout << "\n";
        printChild(C);
        cout << endl;
        printParentsOfChild(LP, C, "   ", "   (Belum masuk playlist manapun)");
    }
}

// [o] Show data parent yang berelasi dengan child tertentu - PIC: Ignasius Rian Febriano
void showParentOfChild(ListParent LP, ListChild LC, string idLagu) {
    adrChild C = findChild(LC, idLagu);
    if (!C) {
        cout << "Lagu dengan ID '" << idLagu << "' tidak ditemukan." << endl;
        return;
    }
    cout << "Lagu: [" << C->info.idLagu << "] " << C->info.judul
         << " - " << C->info.artis << endl;
    printParentsOfChild(LP, C, "  ", "  -> Lagu ini belum masuk ke playlist manapun.");
}

// [p] Hitung jumlah relasi dari 1 elemen parent - PIC: Ignasius Rian Febriano
int countRelasiParent(adrParent P) {
    int count = 0;
    if (P) {
        for (adrRelasi R = P->firstRelasi; R; R = R->next) count++;
    }
    return count;
}

// [p] Tampilkan jumlah relasi dari setiap elemen parent - PIC: Ignasius Rian Febriano
void showCountRelasiAllParent(ListParent LP) {
    if (!LP.first) {
        cout << "List Playlist masih kosong." << endl;
        return;
    }
    cout << "=== JUMLAH LAGU PADA SETIAP PLAYLIST ===" << endl;
    int no = 1;
    for (adrParent P = LP.first; P; P = P->next, no++) {
        cout << no << ". [" << P->info.idPlaylist << "] "
             << P->info.namaPlaylist << " : " << countRelasiParent(P) << " lagu" << endl;
    }
}

// [q] Count relation yang dimiliki oleh child tertentu - PIC: Ignasius Rian Febriano
int countRelasiChild(ListParent LP, adrChild C) {
    if (!C) return 0;
    int count = 0;
    for (adrParent P = LP.first; P; P = P->next) {
        if (findRelasi(P, C)) count++;
    }
    return count;
}

// [r] Count element child yang tidak memiliki relasi - PIC: Nicky Arvin
int countChildTanpaRelasi(ListParent LP, ListChild LC) {
    int count = 0;
    for (adrChild C = LC.first; C; C = C->next) {
        if (countRelasiChild(LP, C) == 0) count++;
    }
    return count;
}

// Menampilkan daftar lagu yang belum memiliki relasi (pendamping [r])
void showChildTanpaRelasi(ListParent LP, ListChild LC) {
    int no = 1;
    for (adrChild C = LC.first; C; C = C->next) {
        if (countRelasiChild(LP, C) == 0) {
            cout << "  " << no++ << ". ";
            printChild(C);
            cout << endl;
        }
    }
}

// [s] Edit relasi / mengganti child dari parent tertentu - PIC: Nicky Arvin
// Return: 0=sukses, 1=parent tdk ada, 2=lagu lama tdk ada, 3=lagu baru tdk ada,
//         4=relasi lama tdk ada, 5=lagu baru sudah ada di playlist
int editRelasi(ListParent &LP, ListChild LC, string idPlaylist, string idLaguLama, string idLaguBaru) {
    adrParent P = findParent(LP, idPlaylist);
    if (!P) return 1;
    adrChild childLama = findChild(LC, idLaguLama);
    if (!childLama) return 2;
    adrChild childBaru = findChild(LC, idLaguBaru);
    if (!childBaru) return 3;
    adrRelasi relLama = findRelasi(P, childLama);
    if (!relLama) return 4;
    if (childLama != childBaru && findRelasi(P, childBaru)) return 5;

    relLama->child = childBaru;
    P->info.totalDurasi = P->info.totalDurasi - childLama->info.durasiDetik + childBaru->info.durasiDetik;
    if (P->info.totalDurasi < 0) P->info.totalDurasi = 0;
    return 0;
}

// Fitur Looping Playlist: memutar semua lagu dalam playlist berulang dari awal setelah habis
int simulasiLoopPlaylist(ListParent LP, string idPlaylist, int jumlahPutaran) {
    if (jumlahPutaran < 1) return 0;
    adrParent P = findParent(LP, idPlaylist);
    if (!P) {
        cout << "Playlist '" << idPlaylist << "' tidak ditemukan." << endl;
        return 0;
    }
    if (!P->firstRelasi) {
        cout << "Playlist [" << P->info.idPlaylist << "] " << P->info.namaPlaylist
             << " belum memiliki lagu untuk diputar." << endl;
        return 0;
    }
    cout << "=== LOOP PLAYLIST: [" << P->info.idPlaylist << "] " << P->info.namaPlaylist
         << " (" << jumlahPutaran << " putaran) ===" << endl;
    int totalDiputar = 0;
    for (int putaran = 1; putaran <= jumlahPutaran; putaran++) {
        cout << "  -- Putaran ke-" << putaran << " --" << endl;
        int trackNo = 1;
        for (adrRelasi R = P->firstRelasi; R; R = R->next, trackNo++, totalDiputar++) {
            cout << "    " << trackNo << ". ";
            printChild(R->child);
            cout << endl;
        }
        if (putaran < jumlahPutaran) {
            cout << "  [Playlist habis -> mengulang kembali ke lagu pertama]" << endl;
        }
    }
    return totalDiputar;
}

void formatDurasi(int totalDetik) {
    int detik = totalDetik % 60;
    cout << totalDetik / 60 << ":" << (detik < 10 ? "0" : "") << detik;
}

void printParent(adrParent P) {
    cout << "[" << P->info.idPlaylist << "] " << P->info.namaPlaylist << " (Total Durasi: ";
    formatDurasi(P->info.totalDurasi);
    cout << ")";
}

void printChild(adrChild C) {
    cout << "[" << C->info.idLagu << "] " << C->info.judul << " - " << C->info.artis << " (";
    formatDurasi(C->info.durasiDetik);
    cout << ")";
}

void clearAllData(ListParent &LP, ListChild &LC) {
    while (LP.first) {
        adrParent hapusP = LP.first;
        LP.first = hapusP->next;
        deleteAllRelasiOfParent(hapusP);
        delete hapusP;
    }
    LP.last = nullptr;

    while (LC.first) {
        adrChild hapusC = LC.first;
        LC.first = hapusC->next;
        delete hapusC;
    }
    LC.last = nullptr;
}
