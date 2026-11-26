
#ifndef AKUN_H
#define AKUN_H

#define UKURAN_KREDENSIAL 32

typedef enum
{
    AKUN_OK,
    AKUN_DUPLIKAT,
    AKUN_SALAH,
    AKUN_ERROR
} HasilAkun;

HasilAkun registerAkun(const char *username, const char *password);
HasilAkun loginAkun(const char *username, const char *password);

#endif
