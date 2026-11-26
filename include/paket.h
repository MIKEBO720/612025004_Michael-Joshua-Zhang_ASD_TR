#ifndef PAKET_H
#define PAKET_H

#define MAKS_PAKET 100
#define PANJANG_NAMA 40
#define ID_MAKS 9999
#define BERAT_MAKS 100000

typedef struct
{
    int id;
    char nama[PANJANG_NAMA];
    int kategori, beratGram, prioritas, tujuan, dikirim;
} Paket;

typedef enum
{
    URUT_ID,
    URUT_PRIORITAS,
    URUT_BERAT
} KunciUrut;

void cetakPaket(const Paket *paket);
void cetakDaftar(const Paket daftar[], int jumlah);
void cariKategori(const Paket daftar[], int jumlah, int kategori);
const Paket *cariBiner(const Paket daftar[], int jumlah, int id);
void bubbleSort(Paket daftar[], int jumlah, KunciUrut kunci, int naik);
void insertionSort(Paket daftar[], int jumlah, KunciUrut kunci, int naik);

#endif
