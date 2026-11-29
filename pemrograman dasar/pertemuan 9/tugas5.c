#include <stdio.h>
#include <string.h>
int main() {
    char cek[52] = {
        'a','b','c','d','e','f','g','h','i','j','k','l','m',
        'n','o','p','q','r','s','t','u','v','w','x','y','z',
        'A','B','C','D','E','F','G','H','I','J','K','L','M',
        'N','O','P','Q','R','S','T','U','V','W','X','Y','Z'
    };
    int jmlh[52] = {0};
    char kalimat[200];
    int i, j, n, pertama = 1;
    printf("Masukkan kalimat: ");
    fgets(kalimat, sizeof(kalimat), stdin);
    kalimat[strcspn(kalimat, "\n")] = '\0';   /* buang enter */
    n = strlen(kalimat);
    for (i = 0; i < n; i++) {
        for (j = 0; j < 52; j++) {
            if (kalimat[i] == cek[j]) {
                jmlh[j]++;
                break;
            }
        }
    }
    printf("Jumlah huruf=%d\n", n);
    for (j = 0; j < 26; j++) {
        int total = jmlh[j] + jmlh[j + 26];
        if (total > 0) {
            if (!pertama) printf(", ");
            printf("%c = %d", cek[j], total);
            pertama = 0;
        }
    }
    printf("\n");
    return 0;
}