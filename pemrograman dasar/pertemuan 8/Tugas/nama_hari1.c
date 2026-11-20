#include <stdio.h>

int main() {
    int dd, mm, yy;
    int kode_bulan_normal[12]  = {1, 4, 4, 0, 2, 5, 0, 3, 6, 1, 4, 6};
    int kode_bulan_kabisat[12] = {0, 3, 4, 0, 2, 5, 0, 3, 6, 1, 4, 6};
    const char *nama_hari[7]    = {"Sabtu", "Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jumat"};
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
    int kode_bulan = is_kabisat ? kode_bulan_kabisat[mm - 1] : kode_bulan_normal[mm - 1];
    int kode_hari  = (dd + kode_bulan + yy + (yy / 4)) % 7;
    printf("Tanggal tersebut adalah hari %s.\n", nama_hari[kode_hari]);
    return 0;
}