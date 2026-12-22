#include "mll.h"

void createListChild(ListChild &LC) {
    LC.first = LC.last = nullptr;
}

adrChild createElmChild(InfoLagu data) {
    return new ElmLagu{data, nullptr, nullptr};
}

// [b] Insert element child (insert last DLL O(1)) - PIC: Nicky Arvin
void insertLastChild(ListChild &LC, adrChild C) {
    if (!C) return;
    C->next = nullptr;
    C->prev = LC.last;
    if (!LC.first) LC.first = C;
    else LC.last->next = C;
    LC.last = C;
}

// [e] Delete element child beserta relasinya di semua parent (DLL) - PIC: Nicky Arvin
bool deleteChildById(ListParent &LP, ListChild &LC, string idLagu) {
    adrChild C = findChild(LC, idLagu);
    if (!C) return false;

    // Bersihkan semua relasi di setiap parent yang menunjuk ke child C (cegah dangling pointer)
    for (adrParent P = LP.first; P; P = P->next) {
        while (removeRelasiFromParent(P, C)) {}
    }

    if (C->prev) C->prev->next = C->next;
    else LC.first = C->next;
    if (C->next) C->next->prev = C->prev;
    else LC.last = C->prev;
    delete C;
    return true;
}

// [h] Find element child - PIC: Nicky Arvin
adrChild findChild(ListChild LC, string idLagu) {
    for (adrChild C = LC.first; C; C = C->next) {
        if (C->info.idLagu == idLagu) return C;
    }
    return nullptr;
}

static void showChildren(ListChild LC, bool backward) {
    adrChild C = backward ? LC.last : LC.first;
    if (!C) {
        cout << "List Lagu masih kosong." << endl;
        return;
    }
    cout << (backward ? "=== DAFTAR LAGU (MUNDUR / DLL PREV) ==="
                      : "=== DAFTAR LAGU ===") << endl;
    for (int no = 1; C; C = backward ? C->prev : C->next, no++) {
        cout << no << ". ";
        printChild(C);
        cout << endl;
    }
}

// [k] Show all data di List Child - PIC: Nicky Arvin
void showAllChild(ListChild LC) { showChildren(LC, false); }

// Traversing mundur DLL ListChild menggunakan pointer prev dari last ke first
void showAllChildBackward(ListChild LC) { showChildren(LC, true); }

// Fitur Looping Lagu Sendiri (Repeat One): memutar lagu tertentu berulang kali
int simulasiLoopLagu(ListChild LC, string idLagu, int jumlahUlang) {
    if (jumlahUlang < 1) return 0;
    adrChild C = findChild(LC, idLagu);
    if (!C) {
        cout << "Lagu '" << idLagu << "' tidak ditemukan." << endl;
        return 0;
    }
    cout << "=== LOOP LAGU TUNGGAL: [" << C->info.idLagu << "] " << C->info.judul
         << " (" << jumlahUlang << "x ulang) ===" << endl;
    for (int i = 1; i <= jumlahUlang; i++) {
        cout << "  Putar ke-" << i << " -> ";
        printChild(C);
        cout << " [ulang lagu lagi]" << endl;
    }
    return jumlahUlang;
}
