#include <stdio.h>
#define MAX_ORDO 19
int main() {
    int ordo;
    int ajaib[MAX_ORDO][MAX_ORDO] = {0};
    int tengah, baris, kolom, angka;
    int i, j;
    do {
        printf("Masukkan ordo (ganjil, antara 3 s/d 19): ");
        if (scanf("%d", &ordo) != 1) {
            printf("Input tidak valid! Masukkan bilangan bulat.\n\n");
            while (getchar() != '\n');
            ordo = 0;
            continue;
        }
        if (ordo < 3 || ordo > 19 || ordo % 2 == 0) {
            printf("Ordo harus ganjil dan berada di antara 3 s/d 19!\n\n");
        }
    } while (ordo < 3 || ordo > 19 || ordo % 2 == 0);
    tengah = ordo / 2;
    baris = 0;
    kolom = tengah;
    angka = 1;
    while (angka <= ordo * ordo) {
        ajaib[baris][kolom] = angka;
        int next_baris = baris - 1;
        int next_kolom = kolom + 1;
        if (next_baris < 0) {
            next_baris = ordo - 1;
        }
        if (next_kolom == ordo) {
            next_kolom = 0;
        }
        if (ajaib[next_baris][next_kolom] != 0 || (baris < 0 && kolom >= ordo)) {
            baris = baris + 1;
        } else {
            baris = next_baris;
            kolom = next_kolom;
        }
        if (baris >= ordo) {
            baris = 0;
        }
        angka++;
    }
    int konstanta_ajaib = ordo * (ordo * ordo + 1) / 2;
    printf("\nBujursangkar Ajaib Ordo %d (Jumlah tiap baris/kolom/diagonal = %d):\n\n",
           ordo, konstanta_ajaib);
    for (i = 0; i < ordo; i++) {
        for (j = 0; j < ordo; j++) {
            printf("%4d", ajaib[i][j]);
        }
        printf("\n");
    }
    return 0;
}