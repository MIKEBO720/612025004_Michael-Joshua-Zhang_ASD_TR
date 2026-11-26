#include <stddef.h>
#include "struktur.h"

/* ================= QUEUE ================= */

void enqueue(Queue *q, int indeks)
{
    int belakang =
        (q->depan + q->jumlah) % MAKS_PAKET;

    q->isi[belakang] = indeks;
    q->jumlah++;
}

int peek(const Queue *q)
{
    return q->jumlah ? q->isi[q->depan] : -1;
}

void dequeue(Queue *q)
{
    q->depan = (q->depan + 1) % MAKS_PAKET;
    q->jumlah--;
}

/* ================= STACK ================= */

void push(Stack *s, int indeks)
{
    s->isi[s->jumlah++] = indeks;
}

int top(const Stack *s)
{
    return s->jumlah ? s->isi[s->jumlah - 1] : -1;
}

void pop(Stack *s)
{
    s->jumlah--;
}

/* ================= HASH TABLE ================= */

static int fungsiHash(int id)
{
    return id % BUCKET;
}

void initHash(Hash *h)
{
    for (int i = 0; i < BUCKET; i++)
    {
        h->kepala[i] = -1;
    }
}

void isiHash(Hash *h, int id, int indeks)
{
    int bucket = fungsiHash(id);

    h->berikut[indeks] = h->kepala[bucket];
    h->kepala[bucket] = indeks;
}

int cariHash(
    const Hash *h,
    const Paket daftar[],
    int id)
{
    for (
        int i = h->kepala[fungsiHash(id)];
        i != -1;
        i = h->berikut[i])
    {
        if (daftar[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

/* ================= BST ================= */

static int bandingBst(const Paket *a, const Paket *b)
{
    if (a->beratGram != b->beratGram)
    {
        return a->beratGram - b->beratGram;
    }

    return a->id - b->id;
}

Node *insertBst(Node *akar, Node *baru)
{
    if (!akar)
    {
        return baru;
    }

    if (bandingBst(baru->paket, akar->paket) < 0)
    {
        akar->kiri = insertBst(akar->kiri, baru);
    }
    else
    {
        akar->kanan = insertBst(akar->kanan, baru);
    }

    return akar;
}

/* Mengambil node terkecil dari subtree kanan */

static Node *lepasMinimum(
    Node *akar,
    Node **minimum)
{
    if (!akar->kiri)
    {
        *minimum = akar;
        return akar->kanan;
    }

    akar->kiri = lepasMinimum(
        akar->kiri,
        minimum);

    return akar;
}

Node *deleteBst(Node *akar, const Paket *paket)
{
    if (!akar)
    {
        return NULL;
    }

    int banding = bandingBst(paket, akar->paket);

    if (banding < 0)
    {
        akar->kiri = deleteBst(akar->kiri, paket);
    }
    else if (banding > 0)
    {
        akar->kanan = deleteBst(akar->kanan, paket);
    }
    else
    {
        if (!akar->kiri)
        {
            return akar->kanan;
        }

        if (!akar->kanan)
        {
            return akar->kiri;
        }

        Node *pengganti;

        Node *kanan = lepasMinimum(
            akar->kanan,
            &pengganti);

        pengganti->kiri = akar->kiri;
        pengganti->kanan = kanan;

        return pengganti;
    }

    return akar;
}

/* Mencari paket berdasarkan berat */

void cariBerat(
    const Node *akar,
    int berat,
    int *jumlahCocok)
{
    if (!akar)
    {
        return;
    }

    int beratAkar = akar->paket->beratGram;

    if (berat <= beratAkar)
    {
        cariBerat(
            akar->kiri,
            berat,
            jumlahCocok);
    }

    if (berat == beratAkar)
    {
        cetakPaket(akar->paket);
        (*jumlahCocok)++;
    }

    if (berat >= beratAkar)
    {
        cariBerat(
            akar->kanan,
            berat,
            jumlahCocok);
    }
}

/* Traversal pre-order, in-order, post-order */

void traversal(const Node *akar, Urutan urutan)
{
    if (!akar)
    {
        return;
    }

    if (urutan == PRE_ORDER)
    {
        cetakPaket(akar->paket);
    }

    traversal(akar->kiri, urutan);

    if (urutan == IN_ORDER)
    {
        cetakPaket(akar->paket);
    }

    traversal(akar->kanan, urutan);

    if (urutan == POST_ORDER)
    {
        cetakPaket(akar->paket);
    }
}