#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAKS_PELANGGAN 100
#define MAKS_LAYANAN 5
#define NAMA_FILE "data_antrian.txt"

typedef struct
{
    int nomorAntrean;
    char idPelanggan[20];
    char nama[50];
    int idLayanan;
    int status;
} Pelanggan;

typedef struct
{
    int idLayanan;
    char nama[20];
} Layanan;

Layanan daftarLayanan[MAKS_LAYANAN] = {
    {1, "Administrasi"}, {2, "Konsultasi"}, {3, "Pembayaran"}, {4, "Pengaduan"}, {5, "Informasi"}};

const char *namaStatus[] = {"Menunggu", "Sedang Dilayani", "Selesai"};

Pelanggan antrean[MAKS_PELANGGAN];
Pelanggan riwayat[MAKS_PELANGGAN];
int jumlahAntrean = 0, jumlahRiwayat = 0, nomorBerikutnya = 1;

int bacaTeks(const char *pesan, char *buf, int ukuran)
{
    while (1)
    {
        printf("%s", pesan);
        if (fgets(buf, ukuran, stdin) == NULL)
            return 0;

        char *enter = strchr(buf, '\n');
        if (enter != NULL)
            *enter = '\0';
        else if (!feof(stdin))
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Input terlalu panjang!\n");
            continue;
        }

        char *awal = buf;
        while (isspace((unsigned char)*awal))
            awal++;
        memmove(buf, awal, strlen(awal) + 1);

        int n = strlen(buf);
        while (n > 0 && isspace((unsigned char)buf[n - 1]))
            buf[--n] = '\0';

        if (n > 0)
            return 1;
        printf("Input tidak boleh kosong!\n");
    }
}

int bacaAngka(const char *pesan, int *nilai)
{
    char buf[32], *akhir;

    while (bacaTeks(pesan, buf, sizeof(buf)))
    {
        errno = 0;
        long n = strtol(buf, &akhir, 10);
        if (*akhir == '\0' && errno != ERANGE && n >= INT_MIN && n <= INT_MAX)
        {
            *nilai = (int)n;
            return 1;
        }
        printf("Input harus berupa angka yang valid!\n");
    }
    return 0;
}

int layananValid(int id)
{
    return id >= 1 && id <= MAKS_LAYANAN;
}

const char *namaLayanan(int id)
{
    return daftarLayanan[id - 1].nama;
}

int pilihLayanan(const char *pesan, int *id)
{
    int i;

    printf("\nDAFTAR LAYANAN\n");
    for (i = 0; i < MAKS_LAYANAN; i++)
        printf("%d. %s\n", daftarLayanan[i].idLayanan, daftarLayanan[i].nama);

    while (bacaAngka(pesan, id))
    {
        if (layananValid(*id))
            return 1;
        printf("Jenis layanan tidak tersedia!\n");
    }
    return 0;
}

Pelanggan *ambilData(int i)
{
    return i < jumlahAntrean ? &antrean[i] : &riwayat[i - jumlahAntrean];
}

int idSudahTerdaftar(const char *id)
{
    int i;
    for (i = 0; i < jumlahAntrean + jumlahRiwayat; i++)
        if (strcmp(ambilData(i)->idPelanggan, id) == 0)
            return 1;
    return 0;
}

void geserAntrean(int indeks)
{
    int i;
    for (i = indeks; i < jumlahAntrean - 1; i++)
        antrean[i] = antrean[i + 1];
    jumlahAntrean--;
}

void tampilkanDetail(Pelanggan *p)
{
    printf("Nomor Antrean : %d\n", p->nomorAntrean);
    printf("ID Pelanggan  : %s\n", p->idPelanggan);
    printf("Nama          : %s\n", p->nama);
    printf("Jenis Layanan : %s\n", namaLayanan(p->idLayanan));
    printf("Status        : %s\n", namaStatus[p->status]);
}

void tampilkanTabel(const char *judul, Pelanggan *data, int jumlah)
{
    int i;

    printf("\n%s\n", judul);
    if (jumlah == 0)
    {
        printf("Belum ada data.\n");
        return;
    }

    printf("%-5s %-12s %-20s %-15s %-10s\n", "No.", "ID", "Nama", "Layanan", "Status");
    for (i = 0; i < jumlah; i++)
        printf("%-5d %-12s %-20s %-15s %-10s\n",
               data[i].nomorAntrean, data[i].idPelanggan, data[i].nama,
               namaLayanan(data[i].idLayanan), namaStatus[data[i].status]);
}

int mintaPelangganAntrean(void)
{
    char id[20];
    int indeks;

    if (jumlahAntrean == 0)
    {
        printf("Belum ada pelanggan dalam antrean.\n");
        return -1;
    }
    if (!bacaTeks("Masukkan ID pelanggan: ", id, sizeof(id)))
        return -1;

    for (indeks = jumlahAntrean - 1; indeks >= 0; indeks--)
        if (strcmp(antrean[indeks].idPelanggan, id) == 0)
            break;

    if (indeks == -1)
        printf("Pelanggan dengan ID %s tidak ditemukan dalam antrean.\n", id);
    else
        tampilkanDetail(&antrean[indeks]);
    return indeks;
}

int konfirmasi(const char *pertanyaan)
{
    int pilihan;
    printf("\n%s\n1. Ya\n0. Tidak\n", pertanyaan);
    return bacaAngka("Pilihan: ", &pilihan) && pilihan == 1;
}

void tambahPelanggan(void)
{
    Pelanggan baru;

    printf("\nTAMBAH DATA PELANGGAN\n");
    if (jumlahAntrean + jumlahRiwayat >= MAKS_PELANGGAN)
    {
        printf("Kapasitas data sudah penuh!\n");
        return;
    }

    while (1)
    {
        if (!bacaTeks("Masukkan ID pelanggan: ", baru.idPelanggan, sizeof(baru.idPelanggan)))
            return;
        if (strpbrk(baru.idPelanggan, " \t|") != NULL)
            printf("ID tidak boleh mengandung spasi atau tanda |!\n");
        else if (idSudahTerdaftar(baru.idPelanggan))
            printf("ID pelanggan sudah terdaftar!\n");
        else
            break;
    }

    if (!bacaTeks("Masukkan nama pelanggan: ", baru.nama, sizeof(baru.nama)) ||
        !pilihLayanan("Pilih jenis layanan: ", &baru.idLayanan))
        return;

    baru.nomorAntrean = nomorBerikutnya++;
    baru.status = 0;
    antrean[jumlahAntrean++] = baru;

    printf("\nPENDAFTARAN BERHASIL\n");
    tampilkanDetail(&baru);
}

void tampilkanData(void)
{
    tampilkanTabel("DATA ANTREAN PELANGGAN", antrean, jumlahAntrean);
    tampilkanTabel("RIWAYAT PELAYANAN", riwayat, jumlahRiwayat);
}

void cariPelanggan(void)
{
    int i, ditemukan = 0;
    char kunci[50];

    printf("\nCARI DATA PELANGGAN\n");
    if (!bacaTeks("Masukkan ID atau nama pelanggan: ", kunci, sizeof(kunci)))
        return;

    for (i = 0; i < jumlahAntrean + jumlahRiwayat; i++)
    {
        Pelanggan *p = ambilData(i);
        if (strcmp(p->idPelanggan, kunci) == 0 || strstr(p->nama, kunci) != NULL)
        {
            printf("\nLokasi: %s\n", i < jumlahAntrean ? "Antrean Aktif" : "Riwayat Pelayanan");
            tampilkanDetail(p);
            ditemukan = 1;
        }
    }

    if (!ditemukan)
        printf("Pelanggan \"%s\" tidak ditemukan.\n", kunci);
}

void ubahPelanggan(void)
{
    int indeks, pilihan;
    Pelanggan *p;

    printf("\nUBAH DATA PELANGGAN\n");
    indeks = mintaPelangganAntrean();
    if (indeks == -1)
        return;
    p = &antrean[indeks];

    printf("\nApa yang ingin diubah?\n1. Nama pelanggan\n2. Jenis layanan\n0. Batal\n");
    if (!bacaAngka("Pilih perubahan: ", &pilihan))
        return;

    if (pilihan == 1)
    {
        if (!bacaTeks("Masukkan nama baru: ", p->nama, sizeof(p->nama)))
            return;
    }
    else if (pilihan == 2)
    {
        if (!pilihLayanan("Pilih jenis layanan baru: ", &p->idLayanan))
            return;
    }
    else
    {
        printf("Perubahan dibatalkan.\n");
        return;
    }

    printf("\nData berhasil diubah!\n");
    tampilkanDetail(p);
}

void hapusPelanggan(void)
{
    int indeks;

    printf("\nHAPUS DATA PELANGGAN\n");
    indeks = mintaPelangganAntrean();
    if (indeks == -1)
        return;

    if (!konfirmasi("Apakah Anda yakin ingin menghapus data ini?"))
    {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    geserAntrean(indeks);
    printf("\nData pelanggan berhasil dihapus! Urutan antrean diperbarui.\n");
}

void prosesAntrean(void)
{
    Pelanggan *p = &antrean[0];

    printf("\nPROSES ANTREAN\n");
    if (jumlahAntrean == 0)
    {
        printf("Tidak ada pelanggan dalam antrean.\n");
        return;
    }

    printf("Pelanggan berikutnya yang akan dilayani:\n");
    tampilkanDetail(p);

    if (!konfirmasi("Apakah Anda ingin memproses pelanggan ini?"))
    {
        printf("Proses pelayanan dibatalkan.\n");
        return;
    }

    p->status = 1;
    printf("\nPelanggan sedang dilayani:\n");
    tampilkanDetail(p);

    p->status = 2;
    riwayat[jumlahRiwayat++] = *p;
    printf("Pelanggan %s telah selesai dilayani.\n", p->nama);
    geserAntrean(0);

    tampilkanTabel("DAFTAR ANTREAN SETELAH PROSES", antrean, jumlahAntrean);
}

void simpanData(void)
{
    FILE *file = fopen(NAMA_FILE, "w");
    int i, berhasil;

    printf("\nSIMPAN DATA\n");
    if (file == NULL)
    {
        printf("Gagal membuka file untuk penyimpanan!\n");
        return;
    }

    fprintf(file, "%d %d %d\n", jumlahAntrean, jumlahRiwayat, nomorBerikutnya);
    for (i = 0; i < jumlahAntrean + jumlahRiwayat; i++)
    {
        Pelanggan *p = ambilData(i);
        fprintf(file, "%d|%s|%d|%d|%s\n", p->nomorAntrean, p->idPelanggan,
                p->idLayanan, p->status, p->nama);
    }

    berhasil = !ferror(file);
    if (fclose(file) != 0)
        berhasil = 0;

    printf(berhasil ? "Data berhasil disimpan!\n" : "Terjadi kesalahan saat menyimpan data!\n");
}

void bacaData(void)
{
    FILE *file = fopen(NAMA_FILE, "r");
    int i;

    printf("\nBACA DATA\n");
    if (file == NULL)
    {
        printf("File %s tidak ditemukan! Silakan simpan data terlebih dahulu.\n", NAMA_FILE);
        return;
    }

    fscanf(file, "%d %d %d", &jumlahAntrean, &jumlahRiwayat, &nomorBerikutnya);
    for (i = 0; i < jumlahAntrean + jumlahRiwayat; i++)
    {
        Pelanggan *p = ambilData(i);
        fscanf(file, " %d|%19[^|]|%d|%d|%49[^\n]", &p->nomorAntrean, p->idPelanggan,
               &p->idLayanan, &p->status, p->nama);
    }
    fclose(file);

    printf("Data berhasil dibaca!\n");
}

void tampilkanLaporan(void)
{
    int jumlah[MAKS_LAYANAN] = {0}, dilayani[MAKS_LAYANAN] = {0};
    int i;

    printf("\nLAPORAN PELAYANAN\n");

    tampilkanTabel("ANTREAN AKTIF", antrean, jumlahAntrean);
    tampilkanTabel("PELANGGAN YANG TELAH DILAYANI", riwayat, jumlahRiwayat);

    for (i = 0; i < jumlahAntrean + jumlahRiwayat; i++)
    {
        Pelanggan *p = ambilData(i);
        jumlah[p->idLayanan - 1]++;
        if (p->status == 2)
            dilayani[p->idLayanan - 1]++;
    }

    printf("\nREKAP BERDASARKAN JENIS LAYANAN\n");
    printf("%-15s %-18s %-15s\n", "Layanan", "Jumlah Pelanggan", "Telah Dilayani");
    for (i = 0; i < MAKS_LAYANAN; i++)
        printf("%-15s %-18d %-15d\n", daftarLayanan[i].nama, jumlah[i], dilayani[i]);
    printf("%-15s %-18d %-15d\n", "TOTAL", jumlahAntrean + jumlahRiwayat, jumlahRiwayat);
}

int main(void)
{
    int pilihan;

    do
    {
        printf("\nSIMULASI ANTRIAN PELAYANAN\n"
               "1. Tambah Data Pelanggan\n"
               "2. Tampilkan Data Pelanggan\n"
               "3. Cari Data Pelanggan\n"
               "4. Ubah Data Pelanggan\n"
               "5. Hapus Data Pelanggan\n"
               "6. Proses Antrean\n"
               "7. Simpan Data\n"
               "8. Baca Data\n"
               "9. Laporan\n"
               "0. Keluar\n");

        if (!bacaAngka("Masukkan pilihan: ", &pilihan))
            break;

        switch (pilihan)
        {
        case 1:
            tambahPelanggan();
            break;
        case 2:
            tampilkanData();
            break;
        case 3:
            cariPelanggan();
            break;
        case 4:
            ubahPelanggan();
            break;
        case 5:
            hapusPelanggan();
            break;
        case 6:
            prosesAntrean();
            break;
        case 7:
            simpanData();
            break;
        case 8:
            bacaData();
            break;
        case 9:
            tampilkanLaporan();
            break;
        case 0:
            break;
        default:
            printf("\nPilihan tidak tersedia!\n");
        }
    } while (pilihan != 0);

    printf("\nProgram selesai. Terima kasih!\n");
    return 0;
}