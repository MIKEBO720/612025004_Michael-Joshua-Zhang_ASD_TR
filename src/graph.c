#include <stdio.h>
#include <string.h>
#include "graph.h"

#define FILE_GRAPH "data/graph.txt"

/* Mengubah status jalan dua arah */

void aturJalan(Graph *g, int a, int b, int aktif)
{
    g->jalan[a][b] = aktif;
    g->jalan[b][a] = aktif;
}

/* Membaca graph awal dari file */

int muatGraph(Graph *g)
{
    FILE *file = fopen(FILE_GRAPH, "r");

    if (!file)
    {
        return 0;
    }

    char baris[128];
    int ruas;

    int benar =
        fgets(baris, sizeof baris, file) &&
        sscanf(
            baris,
            "%4d %4d",
            &g->jumlah,
            &ruas) == 2 &&
        g->jumlah >= GUDANG_UTAMA &&
        g->jumlah <= MAKS_POSKO &&
        ruas >= 0 &&
        ruas <= g->jumlah * (g->jumlah - 1) / 2;

    for (int i = 1; benar && i <= g->jumlah; i++)
    {
        benar =
            fgets(baris, sizeof baris, file) &&
            strchr(baris, '\n');

        if (benar)
        {
            baris[strcspn(baris, "\r\n")] = '\0';

            benar =
                baris[0] != '\0' &&
                strlen(baris) < sizeof g->nama[i];

            if (benar)
            {
                strcpy(g->nama[i], baris);
            }
        }
    }

    for (int i = 0; benar && i < ruas; i++)
    {
        int a, b;

        benar =
            fgets(baris, sizeof baris, file) &&
            sscanf(baris, "%4d %4d", &a, &b) == 2 &&
            a >= 1 &&
            a <= g->jumlah &&
            b >= 1 &&
            b <= g->jumlah &&
            a != b &&
            !g->jalan[a][b];

        if (benar)
        {
            aturJalan(g, a, b, 1);
        }
    }

    fclose(file);
    return benar;
}

/* Menampilkan daftar posko dan jalan */

void cetakPeta(const Graph *g)
{
    for (int i = 1; i <= g->jumlah; i++)
    {
        printf("%d. %s\n", i, g->nama[i]);
    }

    puts("Ruas terbuka:");

    for (int a = 1; a <= g->jumlah; a++)
    {
        for (int b = a + 1; b <= g->jumlah; b++)
        {
            if (g->jalan[a][b])
            {
                printf("%d - %d\n", a, b);
            }
        }
    }
}

/* BFS mencari jalur dengan jumlah ruas minimum */

int bfs(
    const Graph *g,
    int tujuan,
    int rute[])
{
    int parent[MAKS_POSKO + 1] = {0};
    int antrean[MAKS_POSKO];

    int depan = 0;
    int belakang = 0;

    antrean[belakang++] = GUDANG_UTAMA;
    parent[GUDANG_UTAMA] = -1;

    while (
        depan < belakang &&
        parent[tujuan] == 0)
    {
        int a = antrean[depan++];

        for (int b = 1; b <= g->jumlah; b++)
        {
            if (
                g->jalan[a][b] &&
                parent[b] == 0)
            {
                parent[b] = a;
                antrean[belakang++] = b;
            }
        }
    }

    if (parent[tujuan] == 0)
    {
        return 0;
    }

    int jumlah = 0;

    for (
        int i = tujuan;
        i != -1;
        i = parent[i])
    {
        rute[jumlah++] = i;
    }

    return jumlah;
}

/* Menampilkan rute hasil BFS */

void cetakRute(
    const Graph *g,
    const int rute[],
    int jumlah)
{
    if (jumlah == 0)
    {
        puts("Posko tujuan tidak terjangkau.");
        return;
    }

    printf("Rute BFS (%d ruas): ", jumlah - 1);

    for (int i = jumlah - 1; i >= 0; i--)
    {
        printf(
            "%s%s",
            g->nama[rute[i]],
            i > 0 ? " -> " : "\n");
    }
}

/* DFS rekursif */

static void dfs(
    const Graph *g,
    int posko,
    int dikunjungi[])
{
    dikunjungi[posko] = 1;

    printf(
        "%d. %s\n",
        posko,
        g->nama[posko]);

    for (int i = 1; i <= g->jumlah; i++)
    {
        if (
            g->jalan[posko][i] &&
            !dikunjungi[i])
        {
            dfs(g, i, dikunjungi);
        }
    }
}

/* Menampilkan seluruh posko yang terjangkau */

void cetakDfs(const Graph *g)
{
    int dikunjungi[MAKS_POSKO + 1] = {0};

    puts("Posko terjangkau dari gudang (DFS):");

    dfs(g, GUDANG_UTAMA, dikunjungi);

    for (int i = 1; i <= g->jumlah; i++)
    {
        if (!dikunjungi[i])
        {
            printf(
                "Putus akses: %d. %s\n",
                i,
                g->nama[i]);
        }
    }
}