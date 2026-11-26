#include <stdio.h>
#include "paket.h"

void cetakPaket(const Paket *p)
{
    const char *kategori[] = {
        "Medis",
        "Pangan",
        "Sandang"};

    printf(
        "%d | %s | %s | %d g | Prioritas %d | Posko %d | %s\n",
        p->id,
        p->nama,
        kategori[p->kategori - 1],
        p->beratGram,
        p->prioritas,
        p->tujuan,
        p->dikirim ? "DIKIRIM" : "MENUNGGU");
}

void cetakDaftar(const Paket daftar[], int jumlah)
{
    if (jumlah == 0)
    {
        puts("Belum ada paket.");
    }

    for (int i = 0; i < jumlah; i++)
    {
        cetakPaket(&daftar[i]);
    }
}

void cariKategori(
    const Paket daftar[],
    int jumlah,
    int kategori)
{
    int ditemukan = 0;

    for (int i = 0; i < jumlah; i++)
    {
        if (daftar[i].kategori == kategori)
        {
            cetakPaket(&daftar[i]);
            ditemukan++;
        }
    }

    if (ditemukan == 0)
    {
        puts("Paket pada kategori ini tidak ditemukan.");
    }
}

const Paket *cariBiner(
    const Paket daftar[],
    int jumlah,
    int id)
{
    int kiri = 0;
    int kanan = jumlah - 1;

    while (kiri <= kanan)
    {
        int tengah = kiri + (kanan - kiri) / 2;

        if (daftar[tengah].id == id)
        {
            return &daftar[tengah];
        }

        if (daftar[tengah].id < id)
        {
            kiri = tengah + 1;
        }
        else
        {
            kanan = tengah - 1;
        }
    }

    return NULL;
}

static int nilaiKunci(const Paket *p, KunciUrut kunci)
{
    if (kunci == URUT_PRIORITAS)
    {
        return p->prioritas;
    }

    if (kunci == URUT_BERAT)
    {
        return p->beratGram;
    }

    return p->id;
}

static int perluGeser(
    const Paket *a,
    const Paket *b,
    KunciUrut kunci,
    int naik)
{
    int nilaiA = nilaiKunci(a, kunci);
    int nilaiB = nilaiKunci(b, kunci);

    return naik ? nilaiA > nilaiB : nilaiA < nilaiB;
}

void bubbleSort(
    Paket daftar[],
    int jumlah,
    KunciUrut kunci,
    int naik)
{
    for (int batas = jumlah - 1; batas > 0; batas--)
    {
        for (int i = 0; i < batas; i++)
        {

            if (perluGeser(
                    &daftar[i],
                    &daftar[i + 1],
                    kunci,
                    naik))
            {

                Paket sementara = daftar[i];

                daftar[i] = daftar[i + 1];
                daftar[i + 1] = sementara;
            }
        }
    }
}

void insertionSort(
    Paket daftar[],
    int jumlah,
    KunciUrut kunci,
    int naik)
{
    for (int i = 1; i < jumlah; i++)
    {
        Paket dipilih = daftar[i];
        int j = i;

        while (j > 0 && perluGeser(
                            &daftar[j - 1],
                            &dipilih,
                            kunci,
                            naik))
        {

            daftar[j] = daftar[j - 1];
            j--;
        }

        daftar[j] = dipilih;
    }
}