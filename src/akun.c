
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "akun.h"

#define FILE_AKUN "data/akun.txt"

/* Mencari username di database akun */
static int cariAkun(const char *username, char password[])
{
    FILE *file = fopen(FILE_AKUN, "r");

    if (file == NULL)
    {
        return errno == ENOENT ? 0 : -1;
    }

    char baris[2 * UKURAN_KREDENSIAL + 2];
    int ditemukan = 0;

    while (fgets(baris, sizeof baris, file) != NULL)
    {
        if (strchr(baris, '\n') == NULL)
        {
            ditemukan = -1;
            break;
        }

        baris[strcspn(baris, "\r\n")] = '\0';

        char *pemisah = strchr(baris, '|');

        if (pemisah == NULL)
        {
            ditemukan = -1;
            break;
        }

        *pemisah = '\0';
        const char *sandi = pemisah + 1;

        if (baris[0] == '\0' ||
            strlen(baris) >= UKURAN_KREDENSIAL ||
            sandi[0] == '\0' ||
            strlen(sandi) >= UKURAN_KREDENSIAL ||
            strchr(sandi, '|') != NULL)
        {
            ditemukan = -1;
            break;
        }

        if (strcmp(baris, username) == 0)
        {
            strcpy(password, sandi);
            ditemukan = 1;
            break;
        }
    }

    if (ferror(file))
    {
        ditemukan = -1;
    }

    fclose(file);
    return ditemukan;
}

/* Mendaftarkan akun baru */
HasilAkun registerAkun(const char *username, const char *password)
{
    char sandiTersimpan[UKURAN_KREDENSIAL];
    int hasil = cariAkun(username, sandiTersimpan);

    if (hasil == 1)
    {
        return AKUN_DUPLIKAT;
    }

    if (hasil < 0)
    {
        return AKUN_ERROR;
    }

    FILE *file = fopen(FILE_AKUN, "a");

    if (file == NULL)
    {
        return AKUN_ERROR;
    }

    int tertulis = fprintf(file, "%s|%s\n", username, password);
    int ditutup = fclose(file);

    if (tertulis < 0 || ditutup != 0)
    {
        return AKUN_ERROR;
    }

    return AKUN_OK;
}

/* Memeriksa username dan password */
HasilAkun loginAkun(const char *username, const char *password)
{
    char sandiTersimpan[UKURAN_KREDENSIAL];
    int hasil = cariAkun(username, sandiTersimpan);

    if (hasil < 0)
    {
        return AKUN_ERROR;
    }

    if (hasil == 1 &&
        strcmp(password, sandiTersimpan) == 0)
    {
        return AKUN_OK;
    }

    return AKUN_SALAH;
}
