
# SiagaPosko — TR Algoritma dan Struktur Data 2026

**Nama:** Michael Joshua Zhang  
**NIM:** 612025004

## Deskripsi
SiagaPosko adalah aplikasi konsol berbasis bahasa C untuk mengelola paket bantuan bencana, antrean pengiriman, pembatalan distribusi, dan pemeriksaan jalur antarposko.

## Fitur
- Register dan Login
- Tambah dan lihat paket bantuan
- Bubble Sort dan Insertion Sort
- Sequential Search dan Binary Search
- Hash Table dengan collision handling
- Queue FIFO untuk antrean pengiriman
- Stack LIFO untuk pembatalan
- Binary Search Tree (BST) untuk manifest muatan
- Graph BFS dan DFS untuk pemeriksaan jalur
- Penyimpanan dan pemulihan data melalui file TXT

## Cara Kompilasi

Jalankan perintah berikut dari direktori utama proyek:

```cmd
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src\main.c src\akun.c src\io.c src\paket.c src\struktur.c src\graph.c src\sistem.c -o SiagaPosko.exe
```

## Cara Menjalankan

```cmd
SiagaPosko.exe
```

Pastikan folder `data/` dan file `data/graph.txt` tersedia.

## Laporan
Laporan Tugas Rancang tersedia dalam folder `docs/`.
