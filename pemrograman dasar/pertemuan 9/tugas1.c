#include <stdio.h>

void strsisip(char sumber[], const char sisipan[], int posisi) {
    int len_sumber = 0;
    int len_sisipan = 0;
    int i;
    while (sumber[len_sumber] != '\0') {
        len_sumber++;
    }
    while (sisipan[len_sisipan] != '\0') {
        len_sisipan++;
    }
    if (posisi < 0) {
        posisi = 0;
    } else if (posisi > len_sumber) {
        posisi = len_sumber;
    }
    for (i = len_sumber; i >= posisi; i--) {
        sumber[i + len_sisipan] = sumber[i];
    }
    for (i = 0; i < len_sisipan; i++) {
        sumber[posisi + i] = sisipan[i];
    }
}
int main() {
    char teks[100] = "salah orang";
    printf("Sebelum disisipkan : \"%s\"\n", teks);
    strsisip(teks, "se", 6);
    printf("Setelah disisipkan : \"%s\"\n", teks);
    return 0;
}