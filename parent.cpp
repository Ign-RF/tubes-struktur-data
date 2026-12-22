#include "mll.h"

void createListParent(ListParent &LP) {
    LP.first = LP.last = nullptr;
}

adrParent createElmParent(InfoPlaylist data) {
    return new ElmPlaylist{data, nullptr, nullptr, nullptr};
}

// [a] Insert element parent (insert last DLL O(1)) - PIC: Ignasius Rian Febriano
void insertLastParent(ListParent &LP, adrParent P) {
    if (!P) return;
    P->next = nullptr;
    P->prev = LP.last;
    if (!LP.first) LP.first = P;
    else LP.last->next = P;
    LP.last = P;
}

// [d] Delete element parent beserta seluruh node relasinya (DLL) - PIC: Nicky Arvin
bool deleteParentById(ListParent &LP, string idPlaylist) {
    adrParent P = findParent(LP, idPlaylist);
    if (!P) return false;

    deleteAllRelasiOfParent(P);
    if (P->prev) P->prev->next = P->next;
    else LP.first = P->next;
    if (P->next) P->next->prev = P->prev;
    else LP.last = P->prev;
    delete P;
    return true;
}

// [g] Find element Parent - PIC: Ignasius Rian Febriano
adrParent findParent(ListParent LP, string idPlaylist) {
    for (adrParent P = LP.first; P; P = P->next) {
        if (P->info.idPlaylist == idPlaylist) return P;
    }
    return nullptr;
}

static void showParents(ListParent LP, bool backward) {
    adrParent P = backward ? LP.last : LP.first;
    if (!P) {
        cout << "List Playlist masih kosong." << endl;
        return;
    }
    cout << (backward ? "=== DAFTAR PLAYLIST (MUNDUR / DLL PREV) ==="
                      : "=== DAFTAR PLAYLIST ===") << endl;
    for (int no = 1; P; P = backward ? P->prev : P->next, no++) {
        cout << no << ". ";
        printParent(P);
        cout << endl;
    }
}

// [j] Show all data di List Parent - PIC: Ignasius Rian Febriano
void showAllParent(ListParent LP) { showParents(LP, false); }

// Traversing mundur DLL ListParent menggunakan pointer prev dari last ke first
void showAllParentBackward(ListParent LP) { showParents(LP, true); }
