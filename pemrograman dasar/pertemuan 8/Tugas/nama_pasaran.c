#include <stdio.h>

#define NUM_ROWS 20
#define NUM_MONTHS 12

// Tabel tahun sesuai 20 baris pada gambar (akhiran tahun 00..99, siklus 20 tahunan)
// Kolom-0 menangani tahun 1900..1903 (tanda '+' pada 1904..1920)
static const int TABEL_TAHUN[NUM_ROWS][6] = {
    {-1,  4, 24, 44, 64, 84},
    {-1,  5, 25, 45, 65, 85},
    {-1,  6, 26, 46, 66, 86},
    {-1,  7, 27, 47, 67, 87},
    {-1,  8, 28, 48, 68, 88},
    {-1,  9, 29, 49, 69, 89},
    {-1, 10, 30, 50, 70, 90},
    {-1, 11, 31, 51, 71, 91},
    {-1, 12, 32, 52, 72, 92},
    {-1, 13, 33, 53, 73, 93},
    {-1, 14, 34, 54, 74, 94},
    {-1, 15, 35, 55, 75, 95},
    {-1, 16, 36, 56, 76, 96},
    {-1, 17, 37, 57, 77, 97},
    {-1, 18, 38, 58, 78, 98},
    {-1, 19, 39, 59, 79, 99},
    {-1, 20, 40, 60, 80,  0}, // '0' merepresentasikan 2000
    {1900, 21, 41, 61, 81, 1},
    {1901, 22, 42, 62, 82, 2},
    {1902, 23, 43, 63, 83, 3}
};

// Kode bulan (Jan .. Des) untuk tiap baris pada tabel gambar
static const int KODE_BULAN[NUM_ROWS][NUM_MONTHS] = {
    {3, 4, 3, 4, 4, 0, 0, 1, 2, 2, 3, 3},
    {4, 0, 3, 4, 4, 0, 0, 1, 2, 2, 3, 3},
    {4, 0, 3, 4, 4, 0, 0, 1, 2, 2, 3, 3},
    {4, 0, 3, 4, 4, 0, 0, 1, 2, 2, 3, 3},
    {4, 0, 4, 0, 0, 1, 1, 2, 3, 3, 4, 4},
    {0, 1, 4, 0, 0, 1, 1, 2, 3, 3, 4, 4},
    {0, 1, 4, 0, 0, 1, 1, 2, 3, 3, 4, 4},
    {0, 1, 4, 0, 0, 1, 1, 2, 3, 3, 4, 4},
    {0, 1, 0, 1, 1, 2, 2, 3, 4, 4, 0, 0},
    {1, 2, 0, 1, 1, 2, 2, 3, 4, 4, 0, 0},
    {1, 2, 0, 1, 1, 2, 2, 3, 4, 4, 0, 0},
    {1, 2, 0, 1, 1, 2, 2, 3, 4, 4, 0, 0},
    {1, 2, 1, 2, 2, 3, 3, 4, 0, 0, 1, 1},
    {2, 3, 1, 2, 2, 3, 3, 4, 0, 0, 1, 1},
    {2, 3, 1, 2, 2, 3, 3, 4, 0, 0, 1, 1},
    {2, 3, 1, 2, 2, 3, 3, 4, 0, 0, 1, 1},
    {2, 3, 2, 3, 3, 4, 4, 0, 1, 1, 2, 2},
    {3, 4, 2, 3, 3, 4, 4, 0, 1, 1, 2, 2},
    {3, 4, 2, 3, 3, 4, 4, 0, 1, 1, 2, 2},
    {3, 4, 2, 3, 3, 4, 4, 0, 1, 1, 2, 2}
};

// Mencari indeks baris berdasarkan tahun input
static int cari_baris_tahun(int tahun) {
    if (tahun == 1900) return 17;
    if (tahun == 1901) return 18;
    if (tahun == 1902) return 19;
    if (tahun == 1903) return 19; // baris paling bawah di kolom pertama gambar adalah '3' (1903)

    int yy = tahun % 100;
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 1; j < 6; j++) {
            if (TABEL_TAHUN[i][j] == yy) {
                return i;
            }
        }
    }
    return -1;
}

// Menentukan Nama Hari Jawa (Pasaran) dari Total = Tanggal + Kode
static const char *nama_pasaran(int total) {
    // Tabel Total Dari Atas:
    // 0, 5, 10, 15, 20, 25, 30, 35 -> Pon    (total % 5 == 0)
    // 1, 6, 11, 16, 21, 26, 31     -> Wage   (total % 5 == 1)
    // 2, 7, 12, 17, 22, 27, 32     -> Kliwon (total % 5 == 2)
    // 3, 8, 13, 18, 23, 28, 33     -> Legi   (total % 5 == 3)
    // 4, 9, 14, 19, 24, 29, 34     -> Pahing (total % 5 == 4)
    static const char *pasaran[5] = {
        "Pon", "Wage", "Kliwon", "Legi", "Pahing"
    };
    int sisa = ((total % 5) + 5) % 5;
    return pasaran[sisa];
}

int main() {
    int tgl, bln, thn;

    printf("Masukkan tanggal (dd mm yyyy): ");
    if (scanf("%d %d %d", &tgl, &bln, &thn) != 3) {
        printf("Input tidak valid!\n");
        return 1;
    }

    if (bln < 1 || bln > 12 || tgl < 1 || tgl > 31 || thn < 1900) {
        printf("Tanggal, bulan, atau tahun tidak valid!\n");
        return 1;
    }

    int baris = cari_baris_tahun(thn);
    if (baris < 0) {
        printf("Tahun tidak ditemukan dalam tabel.\n");
        return 1;
    }

    int kode = KODE_BULAN[baris][bln - 1];
    int total = tgl + kode;
    const char *hasil_pasaran = nama_pasaran(total);

    printf("Kode bulan/tahun    : %d\n", kode);
    printf("Formula (tgl+kode)  : %d + %d = %d\n", tgl, kode, total);
    printf("Nama Pasaran        : %s\n", hasil_pasaran);

    return 0;
}