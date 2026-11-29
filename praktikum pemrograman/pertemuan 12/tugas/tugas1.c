#include <stdio.h>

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

struct Tanggal besok(struct Tanggal t) {
    t.tanggal++;
    if (t.tanggal > hariDalamBulan(t.bulan, t.tahun)) {
        t.tanggal = 1;
        t.bulan++;
        if (t.bulan > 12) {
            t.bulan = 1;
            t.tahun++;
        }
    }
    return t;
}

int main(void) {
    struct Tanggal hariIni, esok;

    printf("Masukkan tanggal bulan tahun: ");
    if (scanf("%d %d %d", &hariIni.tanggal, &hariIni.bulan,
              &hariIni.tahun) != 3 || !valid(hariIni)) {
        printf("Tanggal tidak valid.\n");
        return 1;
    }

    esok = besok(hariIni);
    printf("Tanggal masukan  : %02d-%02d-%04d\n",
           hariIni.tanggal, hariIni.bulan, hariIni.tahun);
    printf("Tanggal berikutnya: %02d-%02d-%04d\n",
           esok.tanggal, esok.bulan, esok.tahun);
    return 0;
}
