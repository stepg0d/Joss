#include <stdio.h>
#define MAX_LEN 256
char ke_huruf_kecil(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}
int main() {
    char kalimat[MAX_LEN];
    int panjang = 0;
    int kiri, kanan;
    int is_palindrom = 1;
    printf("Kalimat : ");
    if (fgets(kalimat, sizeof(kalimat), stdin) == NULL) {
        return 1;
    }
    while (kalimat[panjang] != '\0') {
        if (kalimat[panjang] == '\n') {
            kalimat[panjang] = '\0';
            break;
        }
        panjang++;
    }
    kiri = 0;
    kanan = panjang - 1;
    while (kiri < kanan) {
        if (kalimat[kiri] == ' ') {
            kiri++;
            continue;
        }
        if (kalimat[kanan] == ' ') {
            kanan--;
            continue;
        }
        if (ke_huruf_kecil(kalimat[kiri]) != ke_huruf_kecil(kalimat[kanan])) {
            is_palindrom = 0;
            break;
        }
        kiri++;
        kanan--;
    }
    if (is_palindrom && panjang > 0) {
        printf("Termasuk PALINDROM\n");
    } else {
        printf("Bukan PALINDROM\n");
    }
    return 0;
}