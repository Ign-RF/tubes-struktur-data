# Tugas Besar Struktur Data — Sistem Manajemen Playlist & Lagu (MLL)

Implementasi **Multi-Linked List (MLL) Tipe A (M:N)** dalam bahasa C++ untuk studi kasus **Sistem Manajemen Playlist & Lagu** (Progress 3 / Final — 19 spesifikasi `a`–`s`).

## Anggota Kelompok

- Ignasius Rian Febriano (`103062500207`)
- Nicky Arvin (`103062500201`)

## Struktur Data

- **List Parent (`ListParent` / Playlist)** — Double Linked List (`first`, `last`, `next`, `prev`)
- **List Child (`ListChild` / Lagu)** — Double Linked List (`first`, `last`, `next`, `prev`)
- **List Relasi (`ElmRelasi`)** — Single Linked List yang menempel di setiap elemen `ElmPlaylist`

## Daftar File

- `mll.h` — Deklarasi struct dan prototipe fungsi MLL
- `parent.cpp` — Implementasi operasi List Parent (Playlist)
- `child.cpp` — Implementasi operasi List Child (Lagu)
- `relasi.cpp` — Implementasi operasi relasi, traversal M:N, dan utilitas
- `main.cpp` — Program utama / menu CLI

## Kompilasi & Jalankan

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
