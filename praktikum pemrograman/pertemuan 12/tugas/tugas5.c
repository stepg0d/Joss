#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define JUMLAH 6

struct Kamus {
    char kata[30];
    char definisi[120];
};

int cariKata(const struct Kamus kamus[], int n, const char *cari) {
    for (int i = 0; i < n; i++)
        if (strcmp(kamus[i].kata, cari) == 0)
            return i;
    return -1;
}

int main(void) {
    struct Kamus kamus[JUMLAH] = {
        {"struct",   "Tipe data bentukan yang mengelompokkan beberapa anggota dengan tipe berbeda."},
        {"array",    "Kumpulan elemen bertipe sama yang disimpan berurutan dan diakses dengan indeks."},
        {"pointer",  "Variabel yang menyimpan alamat memori variabel lain."},
        {"fungsi",   "Blok program bernama yang menjalankan tugas tertentu dan dapat dipanggil berulang."},
        {"variabel", "Lokasi memori bernama untuk menyimpan nilai yang dapat berubah."},
        {"compiler", "Program yang menerjemahkan kode sumber menjadi program yang dapat dijalankan."}
    };
    char masukan[30];

    printf("=== KAMUS ISTILAH PEMROGRAMAN ===\n");
    while (1) {
        printf("Masukkan kata (ketik 'selesai' untuk keluar): ");
        if (fgets(masukan, sizeof masukan, stdin) == NULL) break;
        masukan[strcspn(masukan, "\n")] = '\0';
        for (int i = 0; masukan[i] != '\0'; i++)
            masukan[i] = (char)tolower((unsigned char)masukan[i]);

        if (strcmp(masukan, "selesai") == 0) break;

        int idx = cariKata(kamus, JUMLAH, masukan);
        if (idx >= 0)
            printf("Definisi: %s\n", kamus[idx].definisi);
        else
            printf("Kata \"%s\" tidak ditemukan.\n", masukan);
    }
    printf("Terima kasih.\n");
    return 0;
}
