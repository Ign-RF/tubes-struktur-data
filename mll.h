#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// PROGRESS 3 / FINAL (100% = 19 Spesifikasi / 100 Poin dari 100 Poin)
// Kelompok: Ignasius Rian Febriano (103062500207) & Nicky Arvin (103062500201)
// Kasus: Sistem Manajemen Playlist & Lagu (MLL Tipe A - M ke N)
// - List Parent : ListPlaylist (Double Linked List: first, last, next, prev)
// - List Child  : ListLagu     (Double Linked List: first, last, next, prev)
// - List Relasi : Menempel di dalam setiap elemen ListPlaylist (Single Linked List)
// Spesifikasi selesai 100% (a - s): Progress 1 (a,b,c,f,g,h,j,k) +
//   Progress 2 (d,e,i,l,m,o,p,q) + Progress 3 (n,r,s)
// ============================================================================

// Info element Parent (minimal 3 atribut, minimal 1 integer/real)
struct InfoPlaylist {
    string idPlaylist;
    string namaPlaylist;
    int totalDurasi; // dalam detik, terupdate otomatis dari lagu di dalamnya
};

// Info element Child (minimal 3 atribut, minimal 1 integer/real)
struct InfoLagu {
    string idLagu;
    string judul;
    string artis;
    int durasiDetik;
};

typedef struct ElmPlaylist *adrParent;
typedef struct ElmLagu *adrChild;
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrChild child;
    adrRelasi next;
};

struct ElmPlaylist {
    InfoPlaylist info;
    adrRelasi firstRelasi;
    adrParent next;
    adrParent prev;
};

struct ElmLagu {
    InfoLagu info;
    adrChild next;
    adrChild prev;
};

struct ListParent {
    adrParent first;
    adrParent last;
};

struct ListChild {
    adrChild first;
    adrChild last;
};

// ============================================================================
// BAGIAN LIST PARENT (PLAYLIST - DLL)
// ============================================================================
void createListParent(ListParent &LP);                              // PIC: Ignasius Rian Febriano
adrParent createElmParent(InfoPlaylist data);                       // PIC: Ignasius Rian Febriano
void insertLastParent(ListParent &LP, adrParent P);                 // [a] 5 poin | PIC: Ignasius Rian Febriano
bool deleteParentById(ListParent &LP, string idPlaylist);           // [d] 5 poin | PIC: Nicky Arvin
adrParent findParent(ListParent LP, string idPlaylist);             // [g] 5 poin | PIC: Ignasius Rian Febriano
void showAllParent(ListParent LP);                                  // [j] 5 poin | PIC: Ignasius Rian Febriano
void showAllParentBackward(ListParent LP);                          // Traversing mundur DLL (prev) | PIC: Ignasius Rian Febriano

// ============================================================================
// BAGIAN LIST CHILD (LAGU - DLL)
// ============================================================================
void createListChild(ListChild &LC);                                // PIC: Nicky Arvin
adrChild createElmChild(InfoLagu data);                             // PIC: Nicky Arvin
void insertLastChild(ListChild &LC, adrChild C);                    // [b] 5 poin | PIC: Nicky Arvin
bool deleteChildById(ListParent &LP, ListChild &LC, string idLagu); // [e] 5 poin | PIC: Nicky Arvin
adrChild findChild(ListChild LC, string idLagu);                    // [h] 5 poin | PIC: Nicky Arvin
void showAllChild(ListChild LC);                                    // [k] 5 poin | PIC: Nicky Arvin
void showAllChildBackward(ListChild LC);                            // Traversing mundur DLL (prev) | PIC: Nicky Arvin
int simulasiLoopLagu(ListChild LC, string idLagu, int jumlahUlang); // Loop lagu tunggal (Repeat One) | PIC: Nicky Arvin

// ============================================================================
// BAGIAN RELASI & PENGGABUNGAN LIST
// ============================================================================

// Operasi Dasar & Traversal Searah (PIC: Ignasius Rian Febriano)
adrRelasi findRelasi(adrParent P, adrChild C);                      // [i] 5 poin | PIC: Ignasius Rian Febriano
adrRelasi findRelasiById(ListParent LP, ListChild LC, string idPlaylist, string idLagu); // [i] 5 poin | PIC: Ignasius Rian Febriano
int insertRelasi(ListParent &LP, ListChild LC, string idPlaylist, string idLagu); // [c] 5 poin | PIC: Ignasius Rian Febriano
void showChildOfParent(ListParent LP, string idPlaylist);           // [l] 5 poin | PIC: Ignasius Rian Febriano
void showAllParentWithChild(ListParent LP);                         // [m] 5 poin | PIC: Ignasius Rian Febriano
void showParentOfChild(ListParent LP, ListChild LC, string idLagu); // [o] 5 poin | PIC: Ignasius Rian Febriano
int countRelasiParent(adrParent P);                                 // [p] 5 poin | PIC: Ignasius Rian Febriano
void showCountRelasiAllParent(ListParent LP);                       // [p] 5 poin | PIC: Ignasius Rian Febriano
int countRelasiChild(ListParent LP, adrChild C);                    // [q] 5 poin | PIC: Ignasius Rian Febriano

// Mutasi Kompleks, Cascade Delete, Traversal Balik M:N & Loop Playlist (PIC: Nicky Arvin)
adrRelasi createElmRelasi(adrChild C);                              // PIC: Nicky Arvin
void deleteAllRelasiOfParent(adrParent P);                          // Helper [d] | PIC: Nicky Arvin
bool removeRelasiFromParent(adrParent P, adrChild C);               // Helper [e]/[f] | PIC: Nicky Arvin
int deleteRelasi(ListParent &LP, ListChild LC, string idPlaylist, string idLagu); // [f] 5 poin | PIC: Nicky Arvin
int editRelasi(ListParent &LP, ListChild LC, string idPlaylist, string idLaguLama, string idLaguBaru); // [s] 5 poin | PIC: Nicky Arvin
void showAllChildWithParent(ListParent LP, ListChild LC);           // [n] 10 poin | PIC: Nicky Arvin
int countChildTanpaRelasi(ListParent LP, ListChild LC);             // [r] 5 poin | PIC: Nicky Arvin
void showChildTanpaRelasi(ListParent LP, ListChild LC);             // Pendamping [r] | PIC: Nicky Arvin
int simulasiLoopPlaylist(ListParent LP, string idPlaylist, int jumlahPutaran); // Loop playlist dari awal | PIC: Nicky Arvin

// Utilitas Umum
void formatDurasi(int totalDetik);
void printParent(adrParent P);
void printChild(adrChild C);
void clearAllData(ListParent &LP, ListChild &LC);

#endif
