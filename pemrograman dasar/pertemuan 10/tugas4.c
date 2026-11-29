#include <stdio.h>
#include <string.h>
#include <ctype.h>
int hitungKata(char *str) {
    int jumlah = 0;
    int dalamKata = 0;
    while (*str != '\0') {
        if (isspace((unsigned char)*str)) {
            dalamKata = 0;
        } else if (dalamKata == 0) {
            dalamKata = 1;
            jumlah++;
        }
        str++;
    }
    return jumlah;
}
void hurufBesarAwal(char *str) {
    int awalKata = 1;
    while (*str != '\0') {
        if (isspace((unsigned char)*str)) {
            awalKata = 1;
        } else if (awalKata) {
            *str = toupper((unsigned char)*str);
            awalKata = 0;
        }
        str++;
    }
}
int main() {
    char kalimat[200];
    printf("Masukkan string: ");
    fgets(kalimat, sizeof(kalimat), stdin);
    kalimat[strcspn(kalimat, "\n")] = '\0';   /* buang enter */
    printf("\nJumlah kata : %d\n", hitungKata(kalimat));
    hurufBesarAwal(kalimat);
    printf("Hasil huruf pertama jadi besar: %s\n", kalimat);
    return 0;
}