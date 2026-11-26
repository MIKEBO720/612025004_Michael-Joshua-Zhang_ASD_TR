#ifndef IO_H
#define IO_H

#include <stddef.h>

int bacaTeks(const char *pesan, char *hasil, size_t kapasitas);
int bacaAngka(const char *pesan, int min, int maks, int *hasil);
int kunciAplikasi(void);
void lepasKunciAplikasi(void);
int tambahBaris(const char *path, const char *baris);

#endif