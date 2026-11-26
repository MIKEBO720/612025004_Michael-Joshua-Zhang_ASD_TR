#ifndef GRAPH_H
#define GRAPH_H

#define MAKS_POSKO 15
#define GUDANG_UTAMA 1

typedef struct
{
    int jumlah;
    char nama[MAKS_POSKO + 1][40];
    int jalan[MAKS_POSKO + 1][MAKS_POSKO + 1];
} Graph;

int muatGraph(Graph *g);
void aturJalan(Graph *g, int a, int b, int aktif);
void cetakPeta(const Graph *g);
int bfs(const Graph *g, int tujuan, int rute[]);
void cetakRute(const Graph *g, const int rute[], int jumlah);
void cetakDfs(const Graph *g);

#endif
