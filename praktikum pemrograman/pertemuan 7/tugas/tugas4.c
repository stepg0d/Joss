#include <stdio.h>

#define JML_MHS 4
#define JML_MK  3

double rataMahasiswa(int nilai[][JML_MK], int baris) {
    int jumlah = 0;
    for (int j = 0; j < JML_MK; j++)
        jumlah += nilai[baris][j];
    return (double)jumlah / JML_MK;
}

double rataKelas(int nilai[][JML_MK], int kolom) {
    int jumlah = 0;
    for (int i = 0; i < JML_MHS; i++)
        jumlah += nilai[i][kolom];
    return (double)jumlah / JML_MHS;
}

int tertinggi(int nilai[][JML_MK], int kolom) {
    int maks = nilai[0][kolom];
    for (int i = 1; i < JML_MHS; i++)
        if (nilai[i][kolom] > maks) maks = nilai[i][kolom];
    return maks;
}

int terendah(int nilai[][JML_MK], int kolom) {
    int min = nilai[0][kolom];
    for (int i = 1; i < JML_MHS; i++)
        if (nilai[i][kolom] < min) min = nilai[i][kolom];
    return min;
}

int indeksRataTertinggi(int nilai[][JML_MK]) {
    int idx = 0;
    double maks = rataMahasiswa(nilai, 0);
    for (int i = 1; i < JML_MHS; i++) {
        double r = rataMahasiswa(nilai, i);
        if (r > maks) { maks = r; idx = i; }
    }
    return idx;
}

int main(void) {
    const char *nama[JML_MHS] = {"Ahmad", "Adang", "Dani", "Edi"};
    const char *mk[JML_MK] = {"Bahasa", "Matematika", "Digital"};
    int nilai[JML_MHS][JML_MK] = {
        {81, 90, 62},
        {50, 83, 87},
        {89, 55, 65},
        {77, 70, 92}
    };

    printf("=== Rata-rata Setiap Mahasiswa ===\n");
    for (int i = 0; i < JML_MHS; i++)
        printf("%-6s : %.2f\n", nama[i], rataMahasiswa(nilai, i));

    printf("\n=== Statistik Setiap Mata Kuliah ===\n");
    printf("%-11s %-10s %-9s %-8s\n", "Mata Kuliah", "Rata-rata", "Tertinggi", "Terendah");
    for (int j = 0; j < JML_MK; j++)
        printf("%-11s %-10.2f %-9d %-8d\n", mk[j],
               rataKelas(nilai, j), tertinggi(nilai, j), terendah(nilai, j));

    int best = indeksRataTertinggi(nilai);
    printf("\nMahasiswa dengan rata-rata tertinggi: %s (%.2f)\n",
           nama[best], rataMahasiswa(nilai, best));

    double total = 0;
    for (int i = 0; i < JML_MHS; i++) total += rataMahasiswa(nilai, i);
    printf("Rata-rata kelas keseluruhan: %.2f\n", total / JML_MHS);
    return 0;
}
