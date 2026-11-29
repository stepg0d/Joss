#include <stdio.h>
#include <string.h>

#define NAMA_FILE "data_mahasiswa.txt"

struct Mahasiswa {
    long long nim;
    char nama[50];
    float ipk;
};

void bacaBaris(char *buf, int ukuran) {
    if (fgets(buf, ukuran, stdin) == NULL)
        buf[0] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
}

void tambahData(void) {
    struct Mahasiswa m;
    char baris[100];
    FILE *file;

    printf("NIM  : ");
    bacaBaris(baris, sizeof baris);
    if (sscanf(baris, "%lld", &m.nim) != 1 || m.nim <= 0) {
        printf("NIM tidak valid.\n");
        return;
    }
    printf("Nama : ");
    bacaBaris(m.nama, sizeof m.nama);
    if (m.nama[0] == '\0' || strchr(m.nama, ';') != NULL) {
        printf("Nama tidak valid (kosong atau berisi ';').\n");
        return;
    }
    printf("IPK  : ");
    bacaBaris(baris, sizeof baris);
    if (sscanf(baris, "%f", &m.ipk) != 1 || m.ipk < 0 || m.ipk > 4) {
        printf("IPK tidak valid (0.00 - 4.00).\n");
        return;
    }

    file = fopen(NAMA_FILE, "a");
    if (file == NULL) {
        perror("File gagal dibuka");
        return;
    }
    fprintf(file, "%lld;%s;%.2f\n", m.nim, m.nama, m.ipk);
    fclose(file);
    printf("Data berhasil ditambahkan.\n");
}

void tampilData(void) {
    struct Mahasiswa m;
    char baris[150];
    int jumlah = 0;
    FILE *file = fopen(NAMA_FILE, "r");

    if (file == NULL) {
        printf("File belum tersedia atau gagal dibuka.\n");
        return;
    }
    printf("%-12s | %-20s | %s\n", "NIM", "NAMA", "IPK");
    while (fgets(baris, sizeof baris, file) != NULL) {
        if (sscanf(baris, "%lld;%49[^;];%f", &m.nim, m.nama, &m.ipk) == 3) {
            printf("%-12lld | %-20s | %.2f\n", m.nim, m.nama, m.ipk);
            jumlah++;
        }
    }
    fclose(file);
    if (jumlah == 0)
        printf("(file kosong, belum ada data)\n");
}

void cariData(void) {
    struct Mahasiswa m;
    char baris[150];
    long long cari;
    int ketemu = 0;
    FILE *file;

    printf("Masukkan NIM yang dicari: ");
    bacaBaris(baris, sizeof baris);
    if (sscanf(baris, "%lld", &cari) != 1) {
        printf("NIM tidak valid.\n");
        return;
    }

    file = fopen(NAMA_FILE, "r");
    if (file == NULL) {
        printf("File belum tersedia atau gagal dibuka.\n");
        return;
    }
    while (fgets(baris, sizeof baris, file) != NULL) {
        if (sscanf(baris, "%lld;%49[^;];%f", &m.nim, m.nama, &m.ipk) == 3
            && m.nim == cari) {
            printf("Data ditemukan -> NIM: %lld | Nama: %s | IPK: %.2f\n",
                   m.nim, m.nama, m.ipk);
            ketemu = 1;
            break;
        }
    }
    fclose(file);
    if (!ketemu)
        printf("NIM %lld tidak ditemukan.\n", cari);
}

int main(void) {
    char baris[20];
    int pilihan;

    do {
        printf("\n=== APLIKASI DATA MAHASISWA ===\n");
        printf("1. Tambah data\n2. Tampilkan semua data\n");
        printf("3. Cari berdasarkan NIM\n0. Keluar\nPilihan: ");
        bacaBaris(baris, sizeof baris);
        if (sscanf(baris, "%d", &pilihan) != 1)
            pilihan = -1;

        switch (pilihan) {
            case 1: tambahData(); break;
            case 2: tampilData(); break;
            case 3: cariData();   break;
            case 0: printf("Program selesai.\n"); break;
            default: printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);
    return 0;
}
