#include <stdio.h>
int main() {
    const char teks[] = "POLITEKNIK ELEKTRONIKA NEGERI SURABAYA";
    int panjang = 0;
    int i, j, spasi;
    while (teks[panjang] != '\0') {
        panjang++;
    }
    for (i = 0; i < panjang; i++) {
        for (spasi = 0; spasi < (panjang - 1 - i) / 2; spasi++) {
            printf(" ");
        }
        for (j = 0; j <= i; j++) {
            printf("%c", teks[j]);
        }
        printf("\n");
    }
    return 0;
}