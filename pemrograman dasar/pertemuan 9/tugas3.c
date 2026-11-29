#include <stdio.h>
#define MAX_LEN 512
int main() {
    char teks[MAX_LEN];
    int huruf_kecil = 0;
    int huruf_besar = 0;
    int angka = 0;
    int tanda_baca = 0;
    int total_karakter = 0;
    int i = 0;
    printf("Masukkan kalimat/string:\n");
    if (fgets(teks, sizeof(teks), stdin) == NULL) {
        return 1;
    }
    while (teks[i] != '\0') {
        char c = teks[i];
        if (c == '\n') {
            break;
        }
        if (c >= 'a' && c <= 'z') {
            huruf_kecil++;
        } else if (c >= 'A' && c <= 'Z') {
            huruf_besar++;
        } else if (c >= '0' && c <= '9') {
            angka++;
        } else if (c != ' ' && c != '\t') {
            tanda_baca++;
        }
        i++;
    }
    total_karakter = huruf_kecil + huruf_besar + angka + tanda_baca;
    printf("\nOutput:\n");
    printf("Jumlah Huruf kecil   = %d\n", huruf_kecil);
    printf("Jumlah Huruf besar   = %d\n", huruf_besar);
    printf("Jumlah Angka Numerik = %d\n", angka);
    printf("Jumlah Tanda Baca    = %d\n", tanda_baca);
    printf("Total Karakter       = %d\n", total_karakter);
    return 0;
}