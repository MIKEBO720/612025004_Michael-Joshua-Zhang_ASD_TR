#include <stdio.h>
#include <stdlib.h>
#include "akun.h"
#include "io.h"
#include "sistem.h"

int main(void)
{
    if (!kunciAplikasi())
    {
        puts("Tutup SiagaPosko lain atau periksa folder data/.");
        return EXIT_FAILURE;
    }

    for (;;)
    {
        int pilihan;

        puts("\n=== SIAGAPOSKO ===");
        puts("1. Register");
        puts("2. Login");
        puts("0. Keluar");

        if (!bacaAngka("Pilih: ", 0, 2, &pilihan) || pilihan == 0)
        {
            break;
        }

        char username[UKURAN_KREDENSIAL];
        char password[UKURAN_KREDENSIAL];

        if (!bacaTeks("Username: ", username, sizeof username) || !bacaTeks("Password: ", password, sizeof password))
        {
            break;
        }

        if (pilihan == 1)
        {
            HasilAkun hasil = registerAkun(username, password);

            if (hasil == AKUN_OK)
            {
                puts("Akun berhasil dibuat. Silakan login.");
            }
            else if (hasil == AKUN_DUPLIKAT)
            {
                puts("Username sudah digunakan.");
            }
            else
            {
                puts("Akun gagal disimpan. Periksa folder data/.");
            }
        }
        else
        {
            HasilAkun hasil = loginAkun(username, password);

            if (hasil == AKUN_SALAH)
            {
                puts("Login gagal. Username atau password salah.");
            }
            else if (hasil == AKUN_ERROR)
            {
                puts("Data akun gagal dibaca.");
            }
            else
            {
                printf("Login berhasil. Selamat datang, %s.\n",
                       username);

                if (!menuLogistik())
                {
                    break;
                }
            }
        }
    }

    lepasKunciAplikasi();
    return EXIT_SUCCESS;
}