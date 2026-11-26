#ifndef STRUKTUR_H
#define STRUKTUR_H

#include "paket.h"

#define BUCKET 17

typedef struct
{
    int isi[MAKS_PAKET];
    int depan, jumlah;
} Queue;

typedef struct
{
    int isi[MAKS_PAKET];
    int jumlah;
} Stack;

typedef struct
{
    int kepala[BUCKET];
    int berikut[MAKS_PAKET];
} Hash;

typedef struct Node
{
    const Paket *paket;
    struct Node *kiri, *kanan;
} Node;

typedef enum
{
    PRE_ORDER = 1,
    IN_ORDER,
    POST_ORDER
} Urutan;

void enqueue(Queue *q, int indeks);
int peek(const Queue *q);
void dequeue(Queue *q);

void push(Stack *s, int indeks);
int top(const Stack *s);
void pop(Stack *s);

void initHash(Hash *h);
void isiHash(Hash *h, int id, int indeks);
int cariHash(const Hash *h, const Paket daftar[], int id);

Node *insertBst(Node *akar, Node *baru);
Node *deleteBst(Node *akar, const Paket *paket);
void cariBerat(const Node *akar, int berat, int *jumlahCocok);
void traversal(const Node *akar, Urutan urutan);

#endif