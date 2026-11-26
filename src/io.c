#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

#include "io.h"

#define UKURAN_INPUT 128
#define FILE_KUNCI "data/siagaposko.lock"

#ifdef _WIN32
static HANDLE kunci;
#else
static int kunci;
#endif

int kunciAplikasi(void)
{
#ifdef _WIN32
    kunci = CreateFileA(
        FILE_KUNCI,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    return kunci != INVALID_HANDLE_VALUE;
#else
    kunci = open(FILE_KUNCI, O_RDWR | O_CREAT, 0600);

    if (kunci == -1)
    {
        return 0;
    }

    if (flock(kunci, LOCK_EX | LOCK_NB) == 0)
    {
        return 1;
    }

    close(kunci);
    return 0;
#endif
}

void lepasKunciAplikasi(void)
{
#ifdef _WIN32
    CloseHandle(kunci);
#else
    close(kunci);
#endif
}

int bacaTeks(
    const char *pesan,
    char *hasil,
    size_t kapasitas)
{
    char baris[UKURAN_INPUT];

    for (;;)
    {
        printf("%s", pesan);

        if (fgets(baris, sizeof baris, stdin) == NULL)
        {
            return 0;
        }

        if (strchr(baris, '\n') == NULL && !feof(stdin))
        {
            int ch;

            do
            {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);

            puts("Input terlalu panjang.");
            continue;
        }

        baris[strcspn(baris, "\r\n")] = '\0';

        if (strspn(baris, " \t") == strlen(baris))
        {
            puts("Input tidak boleh kosong.");
        }
        else if (strlen(baris) >= kapasitas || strchr(baris, '|'))
        {
            puts("Input terlalu panjang atau mengandung tanda |.");
        }
        else
        {
            strcpy(hasil, baris);
            return 1;
        }
    }
}

int bacaAngka(
    const char *pesan,
    int min,
    int maks,
    int *hasil)
{
    char baris[UKURAN_INPUT];

    while (bacaTeks(pesan, baris, sizeof baris))
    {
        char *akhir;

        long nilai = strtol(baris, &akhir, 10);

        if (akhir != baris && *akhir == '\0' && nilai >= min && nilai <= maks)
        {
            *hasil = (int)nilai;
            return 1;
        }

        printf(
            "Input tidak valid. Masukkan %d sampai %d.\n",
            min, maks);
    }

    return 0;
}

int tambahBaris(const char *path, const char *baris)
{
    char sementara[UKURAN_INPUT];

    int panjang = snprintf(
        sementara,
        sizeof sementara,
        "%s.tmp",
        path);

    if (panjang < 0 || panjang >= (int)sizeof sementara)
    {
        return 0;
    }

    FILE *asal = fopen(path, "rb");

    if (asal == NULL && errno != ENOENT)
    {
        return 0;
    }

    FILE *tujuan = fopen(sementara, "wb");

    if (tujuan == NULL)
    {
        if (asal)
        {
            fclose(asal);
        }
        return 0;
    }

    int benar = 1;

    if (asal)
    {
        int ch;
        int terakhir = '\n';

        while ((ch = fgetc(asal)) != EOF)
        {
            terakhir = ch;

            if (fputc(ch, tujuan) == EOF)
            {
                benar = 0;
                break;
            }
        }

        if (ferror(asal))
        {
            benar = 0;
        }

        fclose(asal);

        if (benar && terakhir != '\n' && fputc('\n', tujuan) == EOF)
        {
            benar = 0;
        }
    }

    if (benar && fputs(baris, tujuan) == EOF)
    {
        benar = 0;
    }

    if (fclose(tujuan) != 0)
    {
        benar = 0;
    }

    if (benar)
    {
#ifdef _WIN32
        benar = MoveFileExA(
                    sementara,
                    path,
                    MOVEFILE_REPLACE_EXISTING) != 0;
#else
        benar = rename(sementara, path) == 0;
#endif
    }

    if (!benar)
    {
        remove(sementara);
    }

    return benar;
}