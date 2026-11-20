#include <stdio.h>
int main() {
    int dd, mm, yy;
    int bulan_hari_normal[12]  = {6, 3, 3, 0, 5, 2, 0, 4, 1, 6, 3, 1};
    int bulan_hari_kabisat[12] = {0, 4, 3, 0, 5, 2, 0, 4, 1, 6, 3, 1};
    int bulan_pasaran_normal[12]  = {0, 4, 1, 0, 0, 4, 4, 3, 2, 2, 1, 1};
    int bulan_pasaran_kabisat[12] = {1, 0, 1, 0, 0, 4, 4, 3, 2, 2, 1, 1};

    const char *hari[7]    = {"Sabtu", "Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat"};
    const char *pasaran[5] = {"Legi", "Pahing", "Pon", "Wage", "Kliwon"};
    printf("Masukkan tanggal (dd-mm-yy) [tahun 00-99]: ");
    if (scanf("%d-%d-%d", &dd, &mm, &yy) != 3) {
        printf("Format input tidak valid! Gunakan format dd-mm-yy.\n");
        return 1;
    }
    if (mm < 1 || mm > 12 || dd < 1 || dd > 31 || yy < 0 || yy > 99) {
        printf("Nilai tanggal, bulan, atau tahun di luar jangkauan!\n");
        return 1;
    }
    int is_kabisat = (yy % 4 == 0) ? 1 : 0;
    int kb_hari    = is_kabisat ? bulan_hari_kabisat[mm - 1]    : bulan_hari_normal[mm - 1];
    int kb_pasaran = is_kabisat ? bulan_pasaran_kabisat[mm - 1] : bulan_pasaran_normal[mm - 1];
    int raw_hari    = ((dd + yy + (yy / 4)) - kb_hari) % 7;
    int raw_pasaran = (dd + (yy / 4) - kb_pasaran) % 5;
    int kode_hari    = (raw_hari + 7) % 7;
    int kode_pasaran = (raw_pasaran + 5) % 5;
    printf("Tanggal %02d-%02d-19%02d adalah hari %s %s.\n",
           dd, mm, yy, hari[kode_hari], pasaran[kode_pasaran]);
    return 0;
}