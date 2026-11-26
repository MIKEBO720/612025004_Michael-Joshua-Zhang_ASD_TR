#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"
#include "io.h"
#include "sistem.h"
#include "struktur.h"

#define FILE_DATA "data/paket.txt"
#define UKURAN_BARIS 128

typedef struct
{
    Paket daftar[MAKS_PAKET];
    Node node[MAKS_PAKET];

    int jumlah;

    Queue antrean;
    Stack terkirim;
    Hash hash;

    Node *akar;
    Graph graph;
} Sistem;

/* ============ INDEKS DATA ============ */

static void indeksPaketMenunggu(
    Sistem *s,
    int indeks)
{
    enqueue(&s->antrean, indeks);

    s->node[indeks] = (Node){
        .paket = &s->daftar[indeks]};

    s->akar = insertBst(
        s->akar,
        &s->node[indeks]);
}

static void catatPaket(Sistem *s, Paket paket)
{
    int indeks = s->jumlah++;

    s->daftar[indeks] = paket;

    isiHash(
        &s->hash,
        paket.id,
        indeks);

    indeksPaketMenunggu(s, indeks);
}

static void catatKirim(Sistem *s, int indeks)
{
    dequeue(&s->antrean);
    push(&s->terkirim, indeks);

    s->daftar[indeks].dikirim = 1;

    s->akar = deleteBst(
        s->akar,
        &s->daftar[indeks]);
}

static void catatBatal(Sistem *s, int indeks)
{
    pop(&s->terkirim);

    s->daftar[indeks].dikirim = 0;

    indeksPaketMenunggu(s, indeks);
}

/* ============ FILE DATA ============ */

static int bacaPaketFile(
    char baris[],
    Paket *p,
    int jumlahPosko)
{
    int awalNama = 0;

    if (sscanf(
            baris,
            "%9d|%9d|%9d|%9d|%9d|%n",
            &p->id,
            &p->kategori,
            &p->beratGram,
            &p->prioritas,
            &p->tujuan,
            &awalNama) != 5 ||
        awalNama == 0)
    {
        return 0;
    }

    const char *nama = baris + awalNama;

    if (
        strspn(nama, " \t") == strlen(nama) ||
        strlen(nama) >= sizeof p->nama ||
        strchr(nama, '|') ||
        p->id < 1 ||
        p->id > ID_MAKS ||
        p->kategori < 1 ||
        p->kategori > 3 ||
        p->prioritas < 1 ||
        p->prioritas > 3 ||
        p->beratGram < 1 ||
        p->beratGram > BERAT_MAKS ||
        p->tujuan < 1 ||
        p->tujuan > jumlahPosko)
    {
        return 0;
    }

    strcpy(p->nama, nama);
    p->dikirim = 0;

    return 1;
}

/* Mengembalikan kondisi data dari riwayat */

static int terapkanBaris(
    Sistem *s,
    char baris[])
{
    int id, a, b, aktif;
    char sisa;

    if (sscanf(baris, "K|%9d%c", &id, &sisa) == 1)
    {

        int i = peek(&s->antrean);

        if (i < 0 || s->daftar[i].id != id)
        {
            return 0;
        }

        catatKirim(s, i);
    }
    else if (
        sscanf(baris, "B|%9d%c", &id, &sisa) == 1)
    {

        int i = top(&s->terkirim);

        if (i < 0 || s->daftar[i].id != id)
        {
            return 0;
        }

        catatBatal(s, i);
    }
    else if (
        sscanf(
            baris,
            "J|%4d|%4d|%1d%c",
            &a, &b, &aktif, &sisa) == 3)
    {

        if (
            a < 1 ||
            a > s->graph.jumlah ||
            b < 1 ||
            b > s->graph.jumlah ||
            a == b ||
            (aktif != 0 && aktif != 1))
        {
            return 0;
        }

        aturJalan(&s->graph, a, b, aktif);
    }
    else
    {

        Paket p;

        if (
            s->jumlah == MAKS_PAKET ||
            !bacaPaketFile(
                baris,
                &p,
                s->graph.jumlah) ||
            cariHash(
                &s->hash,
                s->daftar,
                p.id) >= 0)
        {
            return 0;
        }

        catatPaket(s, p);
    }

    return 1;
}

static int muatRiwayat(Sistem *s)
{
    FILE *file = fopen(FILE_DATA, "r");

    if (!file)
    {
        return errno == ENOENT;
    }

    char baris[UKURAN_BARIS];
    int benar = 1;

    while (fgets(baris, sizeof baris, file))
    {

        if (!strchr(baris, '\n') && !feof(file))
        {
            benar = 0;
            break;
        }

        baris[strcspn(baris, "\r\n")] = '\0';

        if (!terapkanBaris(s, baris))
        {
            benar = 0;
            break;
        }
    }

    if (ferror(file))
    {
        benar = 0;
    }

    fclose(file);

    return benar;
}

/* ============ TAMBAH PAKET ============ */

static int tambahPaket(Sistem *s)
{
    if (s->jumlah == MAKS_PAKET)
    {
        puts("Kapasitas paket penuh.");
        return 1;
    }

    Paket p = {0};

    if (!bacaAngka(
            "ID paket: ",
            1,
            ID_MAKS,
            &p.id))
    {
        return 0;
    }

    if (
        cariHash(
            &s->hash,
            s->daftar,
            p.id) >= 0)
    {
        puts("ID paket sudah dipakai.");
        return 1;
    }

    cetakPeta(&s->graph);

    if (
        !bacaTeks(
            "Nama paket: ",
            p.nama,
            sizeof p.nama) ||
        !bacaAngka(
            "Kategori [1 Medis, 2 Pangan, 3 Sandang]: ",
            1, 3, &p.kategori) ||
        !bacaAngka(
            "Berat (gram): ",
            1, BERAT_MAKS, &p.beratGram) ||
        !bacaAngka(
            "Prioritas [1 Normal, 2 Tinggi, 3 Mendesak]: ",
            1, 3, &p.prioritas) ||
        !bacaAngka(
            "Nomor posko tujuan: ",
            1, s->graph.jumlah, &p.tujuan))
    {
        return 0;
    }

    char baris[UKURAN_BARIS];

    snprintf(
        baris,
        sizeof baris,
        "%d|%d|%d|%d|%d|%s\n",
        p.id,
        p.kategori,
        p.beratGram,
        p.prioritas,
        p.tujuan,
        p.nama);

    if (tambahBaris(FILE_DATA, baris))
    {
        catatPaket(s, p);
        puts("Paket tercatat dan masuk antrean.");
    }
    else
    {
        puts("Paket gagal disimpan.");
    }

    return 1;
}

/* ============ SORTING ============ */

static int tampilUrut(const Sistem *s)
{
    int kunci, metode, arah;

    if (
        !bacaAngka(
            "Kunci [1 Prioritas, 2 Berat]: ",
            1, 2, &kunci) ||
        !bacaAngka(
            "Algoritma [1 Bubble, 2 Insertion]: ",
            1, 2, &metode) ||
        !bacaAngka(
            "Arah [1 Ascending, 2 Descending]: ",
            1, 2, &arah))
    {
        return 0;
    }

    Paket salinan[MAKS_PAKET];

    memcpy(
        salinan,
        s->daftar,
        s->jumlah * sizeof *salinan);

    if (metode == 1)
    {
        bubbleSort(
            salinan,
            s->jumlah,
            (KunciUrut)kunci,
            arah == 1);
    }
    else
    {
        insertionSort(
            salinan,
            s->jumlah,
            (KunciUrut)kunci,
            arah == 1);
    }

    cetakDaftar(salinan, s->jumlah);
    return 1;
}

/* ============ SEARCHING ============ */

static int lacakPaket(
    const Sistem *s,
    int pakaiHash)
{
    int id;

    if (!bacaAngka(
            "ID yang dicari: ",
            1, ID_MAKS, &id))
    {
        return 0;
    }

    if (pakaiHash)
    {

        int indeks = cariHash(
            &s->hash,
            s->daftar,
            id);

        if (indeks >= 0)
        {
            cetakPaket(&s->daftar[indeks]);
        }
        else
        {
            puts("ID paket tidak ditemukan.");
        }
    }
    else
    {

        Paket salinan[MAKS_PAKET];

        memcpy(
            salinan,
            s->daftar,
            s->jumlah * sizeof *salinan);

        insertionSort(
            salinan,
            s->jumlah,
            URUT_ID,
            1);

        const Paket *p = cariBiner(
            salinan,
            s->jumlah,
            id);

        if (p)
        {
            cetakPaket(p);
        }
        else
        {
            puts("ID paket tidak ditemukan.");
        }
    }

    return 1;
}

/* ============ QUEUE ============ */

static void cetakAntrean(const Sistem *s)
{
    if (s->antrean.jumlah == 0)
    {
        puts("Antrean kosong.");
    }

    for (int i = 0; i < s->antrean.jumlah; i++)
    {

        int posisi =
            (s->antrean.depan + i) % MAKS_PAKET;

        printf("%d. ", i + 1);

        cetakPaket(
            &s->daftar[s->antrean.isi[posisi]]);
    }
}

/* ============ PENGIRIMAN ============ */

static void kirimPaket(Sistem *s)
{
    int i = peek(&s->antrean);

    if (i < 0)
    {
        puts("Antrean kosong.");
        return;
    }

    int rute[MAKS_POSKO];

    int jumlah = bfs(
        &s->graph,
        s->daftar[i].tujuan,
        rute);

    cetakRute(
        &s->graph,
        rute,
        jumlah);

    if (jumlah == 0)
    {
        puts("Paket tetap berada di depan antrean.");
        return;
    }

    char baris[UKURAN_BARIS];

    snprintf(
        baris,
        sizeof baris,
        "K|%d\n",
        s->daftar[i].id);

    if (tambahBaris(FILE_DATA, baris))
    {

        catatKirim(s, i);

        printf(
            "Paket %d tercatat dikirim.\n",
            s->daftar[i].id);
    }
    else
    {
        puts("Pengiriman gagal disimpan.");
    }
}

/* ============ STACK / UNDO ============ */

static void batalKirim(Sistem *s)
{
    int i = top(&s->terkirim);

    if (i < 0)
    {
        puts("Belum ada pengiriman yang bisa dibatalkan.");
        return;
    }

    char baris[UKURAN_BARIS];

    snprintf(
        baris,
        sizeof baris,
        "B|%d\n",
        s->daftar[i].id);

    if (tambahBaris(FILE_DATA, baris))
    {

        catatBatal(s, i);

        printf(
            "Paket %d kembali ke belakang antrean.\n",
            s->daftar[i].id);
    }
    else
    {
        puts("Pembatalan gagal disimpan.");
    }
}

/* ============ RIWAYAT ============ */

static void cetakRiwayat(void)
{
    FILE *file = fopen(FILE_DATA, "r");

    if (!file)
    {
        puts(
            errno == ENOENT
                ? "Riwayat kosong."
                : "Riwayat gagal dibaca.");
        return;
    }

    char baris[UKURAN_BARIS];
    int jumlah = 0;

    while (fgets(baris, sizeof baris, file))
    {

        int id;

        if (sscanf(baris, "K|%9d", &id) == 1)
        {

            printf("Kirim paket %d\n", id);
            jumlah++;
        }
        else if (
            sscanf(baris, "B|%9d", &id) == 1)
        {

            printf("Batal kirim paket %d\n", id);
            jumlah++;
        }
    }

    if (ferror(file))
    {
        puts("Riwayat gagal dibaca.");
    }
    else if (jumlah == 0)
    {
        puts("Riwayat kosong.");
    }

    fclose(file);
}

/* ============ BST ============ */

static int menuMuatan(const Sistem *s)
{
    if (!s->akar)
    {
        puts("Belum ada kandidat muatan.");
        return 1;
    }

    int pilihan;

    if (!bacaAngka(
            "Manifest [1 Pre-order, 2 In-order, 3 Post-order, 4 Cari berat]: ",
            1, 4, &pilihan))
    {
        return 0;
    }

    if (pilihan == 4)
    {

        int berat;
        int hasil = 0;

        if (!bacaAngka(
                "Berat yang dicari (gram): ",
                1, BERAT_MAKS, &berat))
        {
            return 0;
        }

        cariBerat(
            s->akar,
            berat,
            &hasil);

        if (hasil == 0)
        {
            puts("Paket dengan berat tersebut tidak ditemukan.");
        }
    }
    else
    {
        traversal(
            s->akar,
            (Urutan)pilihan);
    }

    return 1;
}

/* ============ GRAPH ============ */

static int menuJalur(Sistem *s)
{
    cetakPeta(&s->graph);

    int pilihan;

    if (!bacaAngka(
            "Jalur [1 Rute BFS, 2 Akses DFS, 3 Ubah ruas, 0 Kembali]: ",
            0, 3, &pilihan))
    {
        return 0;
    }

    if (pilihan == 1)
    {

        int tujuan;
        int rute[MAKS_POSKO];

        if (!bacaAngka(
                "Posko tujuan: ",
                1, s->graph.jumlah, &tujuan))
        {
            return 0;
        }

        int jumlah = bfs(
            &s->graph,
            tujuan,
            rute);

        cetakRute(
            &s->graph,
            rute,
            jumlah);
    }
    else if (pilihan == 2)
    {

        cetakDfs(&s->graph);
    }
    else if (pilihan == 3)
    {

        int a, b, aktif;

        if (
            !bacaAngka(
                "Posko pertama: ",
                1, s->graph.jumlah, &a) ||
            !bacaAngka(
                "Posko kedua: ",
                1, s->graph.jumlah, &b))
        {
            return 0;
        }

        if (a == b)
        {
            puts("Pilih dua posko berbeda.");
            return 1;
        }

        if (!bacaAngka(
                "Status [1 Buka, 0 Tutup]: ",
                0, 1, &aktif))
        {
            return 0;
        }

        char baris[UKURAN_BARIS];

        snprintf(
            baris,
            sizeof baris,
            "J|%d|%d|%d\n",
            a, b, aktif);

        if (tambahBaris(FILE_DATA, baris))
        {

            aturJalan(
                &s->graph,
                a,
                b,
                aktif);

            puts("Ruas berhasil diperbarui.");
        }
        else
        {
            puts("Perubahan ruas gagal disimpan.");
        }
    }

    return 1;
}

/* ============ MENU UTAMA LOGISTIK ============ */

static int jalankanMenu(Sistem *s)
{
    for (;;)
    {
        int pilihan;
        int kategori;

        puts("\n=== MENU LOGISTIK ===");
        puts("1. Tambah paket");
        puts("2. Lihat semua paket");
        puts("3. Urutkan paket");
        puts("4. Cari kategori (sequential)");
        puts("5. Lacak ID (binary search)");
        puts("6. Cek status ID (hash table)");
        puts("7. Lihat antrean");
        puts("8. Kirim paket terdepan");
        puts("9. Batalkan pengiriman terakhir");
        puts("10. Lihat riwayat");
        puts("11. Manifest muatan (BST)");
        puts("12. Peta jalur posko");
        puts("0. Logout");

        if (!bacaAngka(
                "Pilih: ",
                0, 12, &pilihan))
        {
            return 0;
        }

        switch (pilihan)
        {

        case 0:
            puts("Logout berhasil.");
            return 1;

        case 1:
            if (!tambahPaket(s))
            {
                return 0;
            }
            break;

        case 2:
            cetakDaftar(
                s->daftar,
                s->jumlah);
            break;

        case 3:
            if (!tampilUrut(s))
            {
                return 0;
            }
            break;

        case 4:
            if (!bacaAngka(
                    "Kategori [1 Medis, 2 Pangan, 3 Sandang]: ",
                    1, 3, &kategori))
            {
                return 0;
            }

            cariKategori(
                s->daftar,
                s->jumlah,
                kategori);
            break;

        case 5:
        case 6:
            if (!lacakPaket(
                    s,
                    pilihan == 6))
            {
                return 0;
            }
            break;

        case 7:
            cetakAntrean(s);
            break;

        case 8:
            kirimPaket(s);
            break;

        case 9:
            batalKirim(s);
            break;

        case 10:
            cetakRiwayat();
            break;

        case 11:
            if (!menuMuatan(s))
            {
                return 0;
            }
            break;

        case 12:
            if (!menuJalur(s))
            {
                return 0;
            }
            break;
        }
    }
}

/* ============ INISIALISASI SISTEM ============ */

int menuLogistik(void)
{
    Sistem *s = malloc(sizeof *s);

    if (!s)
    {
        puts("Memori logistik tidak tersedia.");
        return 1;
    }

    *s = (Sistem){0};

    initHash(&s->hash);

    int lanjut = 1;

    if (!muatGraph(&s->graph))
    {
        puts("Periksa isi data/graph.txt.");
    }
    else if (!muatRiwayat(s))
    {
        puts("Periksa isi data/paket.txt.");
    }
    else
    {
        lanjut = jalankanMenu(s);
    }

    free(s);

    return lanjut;
}