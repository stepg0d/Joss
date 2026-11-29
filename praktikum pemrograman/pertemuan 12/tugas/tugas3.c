#include <stdio.h>
#include <stdlib.h>

struct Tanggal {
    int tanggal, bulan, tahun;
};

int kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

int hariDalamBulan(int bulan, int tahun) {
    static const int hari[] = {0, 31, 28, 31, 30, 31, 30,
                               31, 31, 30, 31, 30, 31};
    if (bulan == 2 && kabisat(tahun))
        return 29;
    return hari[bulan];
}

int valid(struct Tanggal t) {
    if (t.tahun < 1 || t.bulan < 1 || t.bulan > 12)
        return 0;
    return t.tanggal >= 1 && t.tanggal <= hariDalamBulan(t.bulan, t.tahun);
}

/* Jumlah hari sejak 01-01-0001 sampai tanggal t */
long hariKe(struct Tanggal t) {
    long y = t.tahun - 1;
    long jumlah = y * 365 + y / 4 - y / 100 + y / 400;

    for (int m = 1; m < t.bulan; m++)
        jumlah += hariDalamBulan(m, t.tahun);
    return jumlah + t.tanggal;
}

int main(void) {
    struct Tanggal a, b;

    printf("Tanggal pertama (tgl bln thn): ");
    if (scanf("%d %d %d", &a.tanggal, &a.bulan, &a.tahun) != 3 || !valid(a)) {
        printf("Tanggal tidak valid.\n");
        return 1;
    }
    printf("Tanggal kedua   (tgl bln thn): ");
    if (scanf("%d %d %d", &b.tanggal, &b.bulan, &b.tahun) != 3 || !valid(b)) {
        printf("Tanggal tidak valid.\n");
        return 1;
    }

    printf("Selisih: %ld hari\n", labs(hariKe(b) - hariKe(a)));
    return 0;
}
