# Sistem Manajemen Playlist & Lagu — Multi-Linked List (C++)

Implementasi **Multi-Linked List (MLL) Tipe A (relasi M:N)** berbasis C++ untuk studi kasus **Sistem Manajemen Playlist & Lagu**. Proyek ini merupakan deliverable **Progress 3 / Final** Tugas Besar Struktur Data dengan seluruh **19 spesifikasi (`a`–`s`, 100/100 poin)** plus fitur muat playlist tersimpan, simulasi pemutaran loop, dan traversal mundur Double Linked List.

## Anggota Kelompok

| Nama | NIM | GitHub | Fokus Tanggung Jawab |
| --- | --- | --- | --- |
| Ignasius Rian Febriano | `103062500207` | [@Ign-RF](https://github.com/Ign-RF) | Operasi List Parent (`a`, `g`, `j`), operasi dasar & traversal relasi searah (`c`, `i`, `l`, `m`, `o`, `p`, `q`), traversal mundur parent |
| Nicky Arvin | `103062500201` | [@IkanLari](https://github.com/IkanLari) | Operasi List Child (`b`, `e`, `h`, `k`), cascade delete parent (`d`), mutasi & traversal balik M:N (`f`, `n`, `r`, `s`), simulasi loop & traversal mundur child |

---

## Entity Relationship Diagram (ERD)

Relasi **many-to-many (M:N)** antara `PLAYLIST` dan `LAGU` diwujudkan lewat entitas penghubung `RELASI` (`ElmRelasi`) yang menyimpan pointer langsung ke elemen lagu (`adrChild`).

```mermaid
erDiagram
    PLAYLIST {
        string idPlaylist PK
        string namaPlaylist
        int totalDurasi "detik, sinkron otomatis"
    }

    RELASI {
        adrChild child FK "pointer ke ElmLagu"
        adrRelasi next "pointer relasi berikutnya"
    }

    LAGU {
        string idLagu PK
        string judul
        string artis
        int durasiDetik
    }

    PLAYLIST ||--o{ RELASI : "memiliki (firstRelasi)"
    RELASI }o--|| LAGU : "merujuk ke (child)"
```

---

## Arsitektur Struktur Data (MLL Tipe A)

Program memisahkan penyimpanan utama menjadi dua **Double Linked List** independen (`ListParent` dan `ListChild`), sedangkan setiap node parent memiliki satu **Single Linked List** (`firstRelasi`) sebagai daftar relasi ke node child.

```mermaid
flowchart LR
    subgraph LP["ListParent (DLL: first, last)"]
        direction LR
        P1["PL01 - Chill Coding"]
        P2["PL02 - Semangat Pagi"]
        P1 -->|"next"| P2
        P2 -->|"prev"| P1
    end

    subgraph R1["Sub-list Relasi PL01 (SLL)"]
        direction LR
        R1A["ElmRelasi -> LG01"]
        R1B["ElmRelasi -> LG04"]
        R1A -->|"next"| R1B
    end

    subgraph R2["Sub-list Relasi PL02 (SLL)"]
        direction LR
        R2A["ElmRelasi -> LG02"]
        R2B["ElmRelasi -> LG04"]
        R2A -->|"next"| R2B
    end

    subgraph LC["ListChild (DLL: first, last)"]
        direction LR
        C1["LG01 - Lofi Rain"]
        C2["LG02 - Laskar Pelangi"]
        C4["LG04 - Hati-Hati di Jalan"]
        C1 -->|"next"| C2
        C2 -->|"prev"| C1
        C2 -->|"next"| C4
        C4 -->|"prev"| C2
    end

    P1 -->|"firstRelasi"| R1A
    P2 -->|"firstRelasi"| R2A
    R1A -.->|"child"| C1
    R1B -.->|"child"| C4
    R2A -.->|"child"| C2
    R2B -.->|"child"| C4
```

### Ringkasan Struct Utama (`mll.h`)

| Struct | Jenis List | Atribut |
| --- | --- | --- |
| `InfoPlaylist` | Data Parent | `idPlaylist`, `namaPlaylist`, `totalDurasi` (detik) |
| `InfoLagu` | Data Child | `idLagu`, `judul`, `artis`, `durasiDetik` |
| `ElmPlaylist` | Node DLL Parent | `info`, `firstRelasi`, `next`, `prev` |
| `ElmLagu` | Node DLL Child | `info`, `next`, `prev` |
| `ElmRelasi` | Node SLL Relasi | `child` (`adrChild`), `next` (`adrRelasi`) |
| `ListParent` | Header Parent | `first`, `last` |
| `ListChild` | Header Child | `first`, `last` |

---

## Alur Kerja Program

### 1. Alur Utama CLI (`main.cpp`)

```mermaid
flowchart TD
    Start(["Mulai"]) --> Init["createListParent(LP) & createListChild(LC)"]
    Init --> Menu["Tampilkan Menu 0-23"]
    Menu --> Read["bacaAngka('Pilih menu (0-23)', 0)"]
    Read --> Switch{"Pilihan?"}

    Switch -->|"1-3, 19"| Mutate["Validasi ID / Duplikasi & Mutasi + Update totalDurasi"]
    Switch -->|"4-6"| Delete["Hapus Node + Bersihkan Relasi Terkait"]
    Switch -->|"7-18"| Query["Pencarian, Traversal M:N & Agregasi"]
    Switch -->|"20"| Demo["muatDataContoh: 3 Playlist, 5 Lagu, 6 Relasi"]
    Switch -->|"21-22"| Loop["Simulasi Loop Playlist / Repeat One Lagu"]
    Switch -->|"23"| Back["Traversal Mundur DLL (pointer prev)"]
    Switch -->|"Lainnya"| Invalid["Pesan: Pilihan tidak valid (0-23)"]
    Switch -->|"0"| Cleanup["clearAllData(LP, LC)"]

    Mutate --> Menu
    Delete --> Menu
    Query --> Menu
    Demo --> Menu
    Loop --> Menu
    Back --> Menu
    Invalid --> Menu
    Cleanup --> End(["Selesai"])
```

### 2. Mekanisme Integritas Data & Alur Kritis

- **Cascade Delete Playlist (`[d]` — `deleteParentById`)**: mencari node `P`, memanggil `deleteAllRelasiOfParent(P)` untuk membebaskan seluruh node `ElmRelasi` milik `P`, menyambung ulang pointer `prev`/`next` pada `ListParent`, lalu `delete P`.
- **Cascade Delete Lagu (`[e]` — `deleteChildById`)**: mencari node `C`, memindai seluruh `ListParent` untuk menghapus setiap node `ElmRelasi` yang menunjuk ke `C` (mencegah *dangling pointer*) sembari mengurangi `totalDurasi` playlist terkait, menyambung ulang pointer `prev`/`next` pada `ListChild`, lalu `delete C`.
- **Sinkronisasi Otomatis `totalDurasi`**:
  - Bertambah `+ durasiDetik` saat `insertRelasi` (`[c]`) berhasil.
  - Berkurang `- durasiDetik` (dibatasi minimum `0`) saat `removeRelasiFromParent` dipanggil oleh `[e]` atau `[f]`.
  - Disesuaikan `totalDurasi - durasiLama + durasiBaru` saat `editRelasi` (`[s]`) mengganti lagu di dalam playlist.
- **Validasi Input & Memori**:
  - `bacaTeks` mendukung spasi dan menolak string kosong.
  - `bacaAngka` memulihkan `cin` bila menerima input non-angka serta memvalidasi batas minimum.
  - `clearAllData` dijalankan sebelum program berakhir untuk membebaskan seluruh alokasi `ElmRelasi`, `ElmPlaylist`, dan `ElmLagu`.

### 3. Kode Status Operasi Relasi

| Fungsi | `0` | `1` | `2` | `3` | `4` | `5` |
| --- | --- | --- | --- | --- | --- | --- |
| `insertRelasi` (`[c]`) | Sukses | Playlist tidak ditemukan | Lagu tidak ditemukan | Lagu sudah ada di playlist | — | — |
| `deleteRelasi` (`[f]`) | Sukses | Playlist tidak ditemukan | Lagu tidak ditemukan | Lagu tidak ada di playlist | — | — |
| `editRelasi` (`[s]`) | Sukses | Playlist tidak ditemukan | Lagu lama tidak ditemukan | Lagu baru tidak ditemukan | Lagu lama tidak berelasi dengan playlist | Lagu baru sudah ada di playlist |

---

## Pemetaan Menu CLI & Spesifikasi (`a`–`s`)

> Keterangan notasi kompleksitas: `P` = jumlah playlist, `C` = jumlah lagu, `R_P` = jumlah relasi pada satu playlist, `R_total` = total seluruh node relasi, `k` = jumlah putaran loop.

| Menu | Kode | Deskripsi | Fungsi Utama | File | Kompleksitas | PIC |
| :---: | :---: | --- | --- | --- | :---: | --- |
| 1 | `[a]` | Tambah Playlist | `insertLastParent` | `parent.cpp` | `O(1)`* | Ignasius |
| 2 | `[b]` | Tambah Lagu | `insertLastChild` | `child.cpp` | `O(1)`* | Nicky |
| 3 | `[c]` | Tambah Lagu ke Playlist | `insertRelasi` | `relasi.cpp` | `O(P + C + R_P)` | Ignasius |
| 4 | `[d]` | Hapus Playlist + Relasi | `deleteParentById` | `parent.cpp` | `O(P + R_P)` | Nicky |
| 5 | `[e]` | Hapus Lagu + Semua Relasi | `deleteChildById` | `child.cpp` | `O(C + P + R_total)` | Nicky |
| 6 | `[f]` | Hapus Relasi Tertentu | `deleteRelasi` | `relasi.cpp` | `O(P + C + R_P)` | Nicky |
| 7 | `[g]` | Cari Playlist | `findParent` | `parent.cpp` | `O(P)` | Ignasius |
| 8 | `[h]` | Cari Lagu | `findChild` | `child.cpp` | `O(C)` | Nicky |
| 9 | `[i]` | Cek Relasi Lagu–Playlist | `findRelasiById` | `relasi.cpp` | `O(P + C + R_P)` | Ignasius |
| 10 | `[j]` | Tampilkan Semua Playlist | `showAllParent` | `parent.cpp` | `O(P)` | Ignasius |
| 11 | `[k]` | Tampilkan Semua Lagu | `showAllChild` | `child.cpp` | `O(C)` | Nicky |
| 12 | `[l]` | Tampilkan Lagu dari 1 Playlist | `showChildOfParent` | `relasi.cpp` | `O(P + R_P)` | Ignasius |
| 13 | `[m]` | Tampilkan Semua Playlist + Lagu | `showAllParentWithChild` | `relasi.cpp` | `O(P + R_total)` | Ignasius |
| 14 | `[n]` | Tampilkan Semua Lagu + Playlist (10 poin) | `showAllChildWithParent` | `relasi.cpp` | `O(C * (P + R_total))` | Nicky |
| 15 | `[o]` | Tampilkan Playlist dari 1 Lagu | `showParentOfChild` | `relasi.cpp` | `O(C + P + R_total)` | Ignasius |
| 16 | `[p]` | Hitung Jumlah Lagu per Playlist | `showCountRelasiAllParent` | `relasi.cpp` | `O(P + R_total)` | Ignasius |
| 17 | `[q]` | Hitung Jumlah Playlist dari 1 Lagu | `countRelasiChild` | `relasi.cpp` | `O(P + R_total)` | Ignasius |
| 18 | `[r]` | Hitung & Tampilkan Lagu Tanpa Playlist | `countChildTanpaRelasi` | `relasi.cpp` | `O(C * (P + R_total))` | Nicky |
| 19 | `[s]` | Ganti Lagu pada Playlist | `editRelasi` | `relasi.cpp` | `O(P + C + R_P)` | Nicky |
| 20 | — | Muat Playlist Tersimpan | `muatDataContoh` | `main.cpp` | `O(P + C + R_total)` | Bersama |
| 21 | — | Simulasi Loop Playlist | `simulasiLoopPlaylist` | `relasi.cpp` | `O(P + k * R_P)` | Nicky |
| 22 | — | Simulasi Loop Lagu (*Repeat One*) | `simulasiLoopLagu` | `child.cpp` | `O(C + k)` | Nicky |
| 23 | — | Traversal Mundur DLL (`prev`) | `showAllParentBackward`, `showAllChildBackward` | `parent.cpp`, `child.cpp` | `O(P + C)` | Bersama |
| 0 | — | Bersihkan Memori & Keluar | `clearAllData` | `relasi.cpp` | `O(P + C + R_total)` | Bersama |

*\*Pada CLI, pengecekan duplikasi ID dilakukan terlebih dahulu via `findParent` (`O(P)`) / `findChild` (`O(C)`) sebelum memanggil `insertLastParent` / `insertLastChild` (`O(1)`).*

---

## Playlist Tersimpan (Menu 20)

Menu **20** memuat 3 playlist tersimpan (preset dalam memori) yang aman dipanggil ulang (idempoten) untuk menguji seluruh kasus M:N:

| Playlist | Lagu di Dalamnya | Total Durasi |
| --- | --- | :---: |
| `PL01` — Chill Coding | `LG01` (Lofi Rain — Nujabes, 3:35), `LG04` (Hati-Hati di Jalan — Tulus, 4:02) | `7:37` |
| `PL02` — Semangat Pagi | `LG02` (Laskar Pelangi — Nidji, 3:50), `LG04` (Hati-Hati di Jalan — Tulus, 4:02) | `7:52` |
| `PL03` — Nostalgia 2000an | `LG03` (Dan — Sheila On 7, 4:46), `LG02` (Laskar Pelangi — Nidji, 3:50) | `8:36` |

- `LG02` dan `LG04` masing-masing berada di **2 playlist** (uji relasi M:N pada poin `[n]`, `[o]`, `[q]`).
- `LG05` (Midnight City — M83, 4:03) sengaja **belum memiliki relasi** untuk menguji poin `[r]`.

---

## Struktur Proyek

```text
tubes-struktur-data/
├── mll.h        # Deklarasi struct MLL, typedef pointer, dan prototipe fungsi
├── parent.cpp   # Implementasi CRUD & traversal maju/mundur ListParent (Playlist - DLL)
├── child.cpp    # Implementasi CRUD, traversal maju/mundur & loop lagu ListChild (Lagu - DLL)
├── relasi.cpp   # Implementasi operasi relasi, traversal M:N, loop playlist, & utilitas memori
├── main.cpp     # Entry point, menu CLI (0-23), validasi input, dan playlist tersimpan
└── README.md    # Dokumentasi arsitektur, ERD, alur kerja, dan panduan kompilasi
```

---

## Unduh Executable (Windows)

Jika ingin langsung menjalankan program di Windows tanpa compile ulang, unduh binary static build MinGW pada halaman GitHub Releases:

- **Direct download:** [progress3.exe (v1.0.1)](https://github.com/Ign-RF/tubes-struktur-data/releases/download/v1.0.1/progress3.exe)
- **Halaman rilis:** [Release v1.0.1](https://github.com/Ign-RF/tubes-struktur-data/releases/tag/v1.0.1)
- **Ukuran / SHA-256:** 2.62 MB (`de3d130134ab23f64e20e6bba57a6efd4483cf4d67bddddc2c38721d49db849b`)

> **Catatan:** Karena repositori ini bersifat private, tautan unduhan hanya dapat diakses oleh akun yang sudah memiliki akses ke repositori. Jalankan langsung lewat *double-click* atau `./progress3.exe`, lalu pilih menu `20` untuk memuat playlist tersimpan.

---

## Kompilasi & Jalankan

**Persyaratan:** Compiler C++ dengan dukungan minimal C++11 (`g++`).

**Windows (MinGW, static build):**

```bash
g++ -static main.cpp parent.cpp child.cpp relasi.cpp -o progress3.exe
./progress3.exe
```

**Linux / macOS:**

```bash
g++ main.cpp parent.cpp child.cpp relasi.cpp -o tubes_mll
./tubes_mll
```
