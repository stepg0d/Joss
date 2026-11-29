/*
 * =====================================================================
 *  MINI PROJECT 2 - PEMROGRAMAN (KELAS TKC 2026)
 *  KELOMPOK 10 - SIMULASI ANTRIAN PELAYANAN
 * =====================================================================
 *  Materi yang diterapkan dalam SATU program terintegrasi:
 *   - Array      : antrean[] dan riwayat[] (kapasitas 100, data awal 10+)
 *   - String     : validasi, format nama, pencarian, strcmp()
 *   - Pointer    : pointer ke struct, aritmetika pointer, pass by pointer
 *   - Struct     : Layanan, Pelanggan, Riwayat (Riwayat berisi Pelanggan)
 *   - File       : ifstream, ofstream, fstream (data + log aktivitas)
 *
 *  Pembagian modul (sesuai dokumen tugas):
 *   Mahasiswa 1 : Data Pelanggan & Pengelolaan Antrean  (BAGIAN 1)
 *   Mahasiswa 2 : Proses & Pengelolaan Antrean           (BAGIAN 2)
 *   Mahasiswa 3 : Penyimpanan & Laporan Antrean          (BAGIAN 3)
 *
 *  Kompilasi : g++ -std=c++11 -Wall antrean_pelayanan.cpp -o antrean
 * =====================================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <ctime>
#include <iomanip>
using namespace std;

// ---------------------------------------------------------------------
//  KONSTANTA & STRUCT
// ---------------------------------------------------------------------
const int MAKS = 100;          // kapasitas array
const int JML_LAYANAN = 4;     // jumlah jenis layanan
const string FILE_ANTREAN = "antrean.txt";
const string FILE_RIWAYAT = "riwayat.txt";
const string FILE_LOG     = "log_antrean.txt";

struct Layanan {               // struct 1: jenis layanan
    string kode;
    string nama;
    int    estimasi;           // estimasi menit per pelanggan
};

struct Pelanggan {             // struct 2: data pelanggan dalam antrean
    int    noAntrean;
    string id;
    string nama;
    int    jenisLayanan;       // indeks ke DAFTAR_LAYANAN
    string status;             // "Menunggu", "Ditunda", "Selesai"
};

struct Riwayat {               // struct 3: pelanggan yang telah dilayani
    Pelanggan pelanggan;       // (berelasi dengan struct Pelanggan)
    string    loket;
    string    waktu;
};

const Layanan DAFTAR_LAYANAN[JML_LAYANAN] = {
    {"TLR", "Teller",             5},
    {"CS",  "Customer Service",  10},
    {"PBY", "Pembayaran Tagihan", 7},
    {"PGD", "Pengaduan",         15}
};

int nomorBerikut = 1;          // nomor antrean berikutnya

// ---------------------------------------------------------------------
//  UTILITAS STRING
// ---------------------------------------------------------------------
string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string besar(string s) {                       // ubah ke HURUF BESAR
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

string formatNama(string s) {                  // "budi santoso" -> "Budi Santoso"
    bool awalKata = true;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (isspace(c)) awalKata = true;
        else if (awalKata) { s[i] = (char)toupper(c); awalKata = false; }
        else s[i] = (char)tolower(c);
    }
    return s;
}

bool semuaAngka(const string &s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool namaValid(const string &s) {              // huruf & spasi, 3-25 karakter
    if (s.size() < 3 || s.size() > 25) return false;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (!isalpha(c) && c != ' ' && c != '.') return false;
    }
    return true;
}

bool idValid(const string &s) {                // huruf/angka, 3-8 karakter
    if (s.size() < 3 || s.size() > 8) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isalnum((unsigned char)s[i])) return false;
    return true;
}

vector<string> pecah(const string &baris, char pemisah) {
    vector<string> hasil;
    stringstream ss(baris);
    string bagian;
    while (getline(ss, bagian, pemisah)) hasil.push_back(bagian);
    return hasil;
}

string waktuSekarang() {
    time_t t = time(0);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&t));
    return string(buf);
}

// ---------------------------------------------------------------------
//  UTILITAS INPUT & TAMPILAN
// ---------------------------------------------------------------------
string bacaBaris(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) { cout << "\n"; exit(0); }
    return trim(s);
}

int bacaAngka(const string &prompt, int mn, int mx) {
    while (true) {
        string s = bacaBaris(prompt);
        if (semuaAngka(s) && s.size() <= 6) {
            int v = atoi(s.c_str());
            if (v >= mn && v <= mx) return v;
        }
        cout << "  [!] Masukkan angka " << mn << " - " << mx << ".\n";
    }
}

void garis(int n, char c = '=') { cout << string(n, c) << "\n"; }

void tampilPilihanLayanan() {
    for (int i = 0; i < JML_LAYANAN; i++)
        cout << "   " << (i + 1) << ". " << DAFTAR_LAYANAN[i].nama
             << " (est. " << DAFTAR_LAYANAN[i].estimasi << " menit)\n";
}

void headerAntrean() {
    cout << left << setw(6) << "No" << setw(9) << "ID" << setw(27) << "Nama"
         << setw(22) << "Layanan" << setw(10) << "Status" << "\n";
    garis(74, '-');
}

void barisAntrean(const Pelanggan *p) {
    cout << left << setw(6) << p->noAntrean << setw(9) << p->id
         << setw(27) << p->nama << setw(22) << DAFTAR_LAYANAN[p->jenisLayanan].nama
         << setw(10) << p->status << "\n";
}

// ---------------------------------------------------------------------
//  LOG AKTIVITAS  (fstream)
// ---------------------------------------------------------------------
void catatLog(const string &aksi) {
    fstream f(FILE_LOG.c_str(), ios::out | ios::app);   // fstream: tulis (append)
    if (f.is_open()) f << "[" << waktuSekarang() << "] " << aksi << "\n";
}

// =====================================================================
//  BAGIAN 1 - MAHASISWA 1 : DATA PELANGGAN & PENGELOLAAN ANTREAN
// =====================================================================

// Mengembalikan pointer ke pelanggan dengan ID tertentu (NULL jika tidak ada)
Pelanggan *cariID(Pelanggan *data, int jml, const string &id) {
    string kunci = besar(id);
    for (Pelanggan *p = data; p < data + jml; p++)
        if (strcmp(besar(p->id).c_str(), kunci.c_str()) == 0) return p;
    return NULL;
}

bool idSudahAda(Pelanggan *ant, int jmlA, Riwayat *rw, int jmlR, const string &id) {
    if (cariID(ant, jmlA, id) != NULL) return true;
    string kunci = besar(id);
    for (Riwayat *r = rw; r < rw + jmlR; r++)
        if (strcmp(besar(r->pelanggan.id).c_str(), kunci.c_str()) == 0) return true;
    return false;
}

// 1. Tambah data (input + validasi)
void tambahData(Pelanggan *ant, int *jmlA, Riwayat *rw, int *jmlR) {
    cout << "\n--- TAMBAH PELANGGAN KE ANTREAN ---\n";
    if (*jmlA >= MAKS) { cout << "[!] Antrean penuh.\n"; return; }

    string id;
    while (true) {
        id = besar(bacaBaris("ID Pelanggan (3-8 huruf/angka)  : "));
        if (!idValid(id))                          cout << "  [!] ID tidak valid.\n";
        else if (idSudahAda(ant, *jmlA, rw, *jmlR, id)) cout << "  [!] ID sudah terdaftar.\n";
        else break;
    }

    string nama;
    while (true) {
        nama = formatNama(bacaBaris("Nama (3-25 huruf)                : "));
        if (namaValid(nama)) break;
        cout << "  [!] Nama hanya boleh huruf/spasi, 3-25 karakter.\n";
    }

    cout << "Jenis layanan:\n";
    tampilPilihanLayanan();
    int jenis = bacaAngka("Pilih layanan (1-4)               : ", 1, JML_LAYANAN) - 1;

    Pelanggan *p = ant + *jmlA;                    // pointer ke slot kosong
    p->noAntrean   = nomorBerikut++;
    p->id          = id;
    p->nama        = nama;
    p->jenisLayanan = jenis;
    p->status      = "Menunggu";
    (*jmlA)++;

    cout << "[OK] " << p->nama << " masuk antrean dengan nomor " << p->noAntrean << ".\n";
    catatLog("TAMBAH  no=" + to_string(p->noAntrean) + " id=" + p->id);
}

// 2. Tampilkan data: antrean aktif + pelanggan yang telah dilayani
void tampilData(Pelanggan *ant, int jmlA, Riwayat *rw, int jmlR) {
    cout << "\n=== ANTREAN AKTIF (" << jmlA << " pelanggan) ===\n";
    if (jmlA == 0) cout << "(kosong)\n";
    else {
        headerAntrean();
        for (Pelanggan *p = ant; p < ant + jmlA; p++) barisAntrean(p);
    }

    cout << "\n=== PELANGGAN TELAH DILAYANI (" << jmlR << " pelanggan) ===\n";
    if (jmlR == 0) { cout << "(belum ada)\n"; return; }
    cout << left << setw(6) << "No" << setw(9) << "ID" << setw(27) << "Nama"
         << setw(22) << "Layanan" << setw(10) << "Loket" << "Waktu\n";
    garis(88, '-');
    for (Riwayat *r = rw; r < rw + jmlR; r++)
        cout << left << setw(6) << r->pelanggan.noAntrean << setw(9) << r->pelanggan.id
             << setw(27) << r->pelanggan.nama
             << setw(22) << DAFTAR_LAYANAN[r->pelanggan.jenisLayanan].nama
             << setw(10) << r->loket << r->waktu << "\n";
}

// 4. Ubah data nama / jenis layanan melalui pointer
void ubahData(Pelanggan *ant, int jmlA) {
    cout << "\n--- UBAH DATA PELANGGAN ---\n";
    string id = bacaBaris("ID pelanggan yang diubah : ");
    Pelanggan *p = cariID(ant, jmlA, id);            // pointer ke elemen array
    if (p == NULL) { cout << "[!] ID tidak ditemukan di antrean aktif.\n"; return; }

    cout << "Data saat ini : "; cout << p->noAntrean << " | " << p->id << " | " << p->nama
         << " | " << DAFTAR_LAYANAN[p->jenisLayanan].nama << "\n";
    cout << "(Kosongkan / tekan Enter untuk tidak mengubah)\n";

    while (true) {
        string nama = bacaBaris("Nama baru                : ");
        if (nama.empty()) break;
        nama = formatNama(nama);
        if (namaValid(nama)) { p->nama = nama; break; }
        cout << "  [!] Nama tidak valid.\n";
    }

    tampilPilihanLayanan();
    int jenis = bacaAngka("Layanan baru (0 = tetap)   : ", 0, JML_LAYANAN);
    if (jenis != 0) p->jenisLayanan = jenis - 1;

    cout << "[OK] Data diperbarui.\n";
    catatLog("UBAH    id=" + p->id);
}

// 5. Hapus data (pembatalan antrean) dengan menggeser elemen array
void hapusDariAntrean(Pelanggan *data, int *jml, Pelanggan *target) {
    for (Pelanggan *p = target; p < data + *jml - 1; p++)
        *p = *(p + 1);                                // geser ke kiri via pointer
    (*jml)--;
}

void hapusData(Pelanggan *ant, int *jmlA) {
    cout << "\n--- HAPUS PELANGGAN DARI ANTREAN ---\n";
    string id = bacaBaris("ID pelanggan yang dihapus : ");
    Pelanggan *p = cariID(ant, *jmlA, id);
    if (p == NULL) { cout << "[!] ID tidak ditemukan.\n"; return; }

    cout << "Hapus " << p->nama << " (No. " << p->noAntrean << ")? (y/n): ";
    string jawab = bacaBaris("");
    if (besar(jawab) != "Y") { cout << "Dibatalkan.\n"; return; }

    string idLog = p->id;
    hapusDariAntrean(ant, jmlA, p);
    cout << "[OK] Pelanggan dihapus dari antrean.\n";
    catatLog("HAPUS   id=" + idLog);
}

// =====================================================================
//  BAGIAN 2 - MAHASISWA 2 : PROSES & PENGELOLAAN ANTREAN
// =====================================================================

// 3. Cari data berdasarkan ID atau nama (strcmp + pencarian sebagian)
void cariData(Pelanggan *ant, int jmlA, Riwayat *rw, int jmlR) {
    cout << "\n--- CARI DATA (ID atau Nama) ---\n";
    string kunci = besar(bacaBaris("Kata kunci : "));
    if (kunci.empty()) { cout << "[!] Kata kunci kosong.\n"; return; }

    int ketemu = 0;
    cout << "\nHasil di antrean aktif:\n";
    headerAntrean();
    for (Pelanggan *p = ant; p < ant + jmlA; p++) {
        string idB = besar(p->id), namaB = besar(p->nama);
        bool cocok = strcmp(idB.c_str(), kunci.c_str()) == 0 ||
                     strcmp(namaB.c_str(), kunci.c_str()) == 0 ||
                     namaB.find(kunci) != string::npos;
        if (cocok) { barisAntrean(p); ketemu++; }
    }

    cout << "\nHasil di pelanggan yang telah dilayani:\n";
    garis(74, '-');
    for (Riwayat *r = rw; r < rw + jmlR; r++) {
        string idB = besar(r->pelanggan.id), namaB = besar(r->pelanggan.nama);
        bool cocok = strcmp(idB.c_str(), kunci.c_str()) == 0 ||
                     strcmp(namaB.c_str(), kunci.c_str()) == 0 ||
                     namaB.find(kunci) != string::npos;
        if (cocok) { barisAntrean(&r->pelanggan); ketemu++; }
    }
    if (ketemu == 0) cout << "[!] Data tidak ditemukan.\n";
    else cout << "\nDitemukan " << ketemu << " data.\n";
}

// Perbarui status antrean melalui pointer
void perbaruiStatus(Pelanggan *p, const string &statusBaru) {
    p->status = statusBaru;
}

// Panggil, layani, dan pindahkan pelanggan terdepan ke riwayat
void layaniBerikutnya(Pelanggan *ant, int *jmlA, Riwayat *rw, int *jmlR) {
    if (*jmlR >= MAKS) { cout << "[!] Riwayat penuh.\n"; return; }

    Pelanggan *p = NULL;
    for (Pelanggan *q = ant; q < ant + *jmlA; q++)
        if (q->status == "Menunggu") { p = q; break; }   // terdepan yang menunggu

    if (p == NULL) { cout << "[!] Tidak ada pelanggan berstatus Menunggu.\n"; return; }

    cout << "\n>> MEMANGGIL NOMOR " << p->noAntrean << " - " << p->nama
         << " (" << DAFTAR_LAYANAN[p->jenisLayanan].nama << ")\n";
    int loket = bacaAngka("Dilayani di loket (1-3) : ", 1, 3);

    Riwayat *r = rw + *jmlR;                             // salin ke riwayat
    r->pelanggan        = *p;
    r->pelanggan.status = "Selesai";
    r->loket            = "Loket " + to_string(loket);
    r->waktu            = waktuSekarang();
    (*jmlR)++;

    string idLog = p->id;
    int noLog = p->noAntrean;
    hapusDariAntrean(ant, jmlA, p);                      // hapus dari antrean aktif
    cout << "[OK] Pelayanan selesai. Sisa antrean aktif: " << *jmlA << ".\n";
    catatLog("LAYANI  no=" + to_string(noLog) + " id=" + idLog + " " + r->loket);
}

void ubahStatusAntrean(Pelanggan *ant, int jmlA) {
    string id = bacaBaris("ID pelanggan : ");
    Pelanggan *p = cariID(ant, jmlA, id);
    if (p == NULL) { cout << "[!] ID tidak ditemukan.\n"; return; }

    cout << "Status saat ini: " << p->status << "\n";
    cout << "   1. Menunggu\n   2. Ditunda\n";
    int pilih = bacaAngka("Status baru (1-2) : ", 1, 2);
    perbaruiStatus(p, pilih == 1 ? "Menunggu" : "Ditunda");
    cout << "[OK] Status " << p->nama << " menjadi " << p->status << ".\n";
    catatLog("STATUS  id=" + p->id + " -> " + p->status);
}

// 6. Proses transaksi
void prosesTransaksi(Pelanggan *ant, int *jmlA, Riwayat *rw, int *jmlR) {
    while (true) {
        cout << "\n--- PROSES TRANSAKSI ANTREAN ---\n";
        cout << " 1. Layani pelanggan berikutnya\n";
        cout << " 2. Perbarui status antrean (Menunggu / Ditunda)\n";
        cout << " 0. Kembali\n";
        int pilih = bacaAngka("Pilih : ", 0, 2);
        if (pilih == 0) return;
        if (pilih == 1) layaniBerikutnya(ant, jmlA, rw, jmlR);
        else            ubahStatusAntrean(ant, *jmlA);
    }
}

// =====================================================================
//  BAGIAN 3 - MAHASISWA 3 : PENYIMPANAN & LAPORAN
// =====================================================================

// Data awal (10 antrean + 3 riwayat) bila file belum ada
void isiDataAwal(Pelanggan *ant, int *jmlA, Riwayat *rw, int *jmlR) {
    const Pelanggan awalAnt[10] = {
        {4,  "P004", "Budi Santoso",    0, "Menunggu"},
        {5,  "P005", "Dewi Lestari",    1, "Menunggu"},
        {6,  "P006", "Agus Prasetyo",   2, "Menunggu"},
        {7,  "P007", "Rina Wulandari",  0, "Menunggu"},
        {8,  "P008", "Hendra Wijaya",   3, "Ditunda"},
        {9,  "P009", "Maya Anggraini",  1, "Menunggu"},
        {10, "P010", "Fajar Nugroho",   2, "Menunggu"},
        {11, "P011", "Lestari Handayani", 0, "Menunggu"},
        {12, "P012", "Rizky Ramadhan",  3, "Menunggu"},
        {13, "P013", "Putri Maharani",  1, "Menunggu"}
    };
    const Riwayat awalRw[3] = {
        {{1, "P001", "Siti Aminah",   0, "Selesai"}, "Loket 1", "2026-11-25 08:05"},
        {{2, "P002", "Joko Widodo",   1, "Selesai"}, "Loket 2", "2026-11-25 08:17"},
        {{3, "P003", "Ani Kurniawati", 2, "Selesai"}, "Loket 3", "2026-11-25 08:26"}
    };
    *jmlA = 0; *jmlR = 0;
    for (int i = 0; i < 10; i++) { *(ant + *jmlA) = awalAnt[i]; (*jmlA)++; }
    for (int i = 0; i < 3;  i++) { *(rw + *jmlR)  = awalRw[i];  (*jmlR)++; }
}

void hitungNomorBerikut(Pelanggan *ant, int jmlA, Riwayat *rw, int jmlR) {
    int maks = 0;
    for (Pelanggan *p = ant; p < ant + jmlA; p++) if (p->noAntrean > maks) maks = p->noAntrean;
    for (Riwayat *r = rw; r < rw + jmlR; r++)
        if (r->pelanggan.noAntrean > maks) maks = r->pelanggan.noAntrean;
    nomorBerikut = maks + 1;
}

bool isiPelanggan(const vector<string> &f, Pelanggan &p) {
    if (f.size() < 5) return false;
    if (!semuaAngka(f[0]) || !semuaAngka(f[3])) return false;
    int jenis = atoi(f[3].c_str());
    if (jenis < 0 || jenis >= JML_LAYANAN) return false;
    p.noAntrean = atoi(f[0].c_str());
    p.id = f[1]; p.nama = f[2]; p.jenisLayanan = jenis; p.status = f[4];
    return true;
}

// 7. Simpan data ke file (ofstream)
bool simpanData(Pelanggan *ant, int jmlA, Riwayat *rw, int jmlR) {
    ofstream fa(FILE_ANTREAN.c_str());
    if (!fa.is_open()) return false;
    for (Pelanggan *p = ant; p < ant + jmlA; p++)
        fa << p->noAntrean << '|' << p->id << '|' << p->nama << '|'
           << p->jenisLayanan << '|' << p->status << '\n';
    fa.close();

    ofstream fr(FILE_RIWAYAT.c_str());
    if (!fr.is_open()) return false;
    for (Riwayat *r = rw; r < rw + jmlR; r++)
        fr << r->pelanggan.noAntrean << '|' << r->pelanggan.id << '|' << r->pelanggan.nama << '|'
           << r->pelanggan.jenisLayanan << '|' << r->pelanggan.status << '|'
           << r->loket << '|' << r->waktu << '\n';
    fr.close();

    catatLog("SIMPAN  antrean=" + to_string(jmlA) + " riwayat=" + to_string(jmlR));
    return true;
}

// 8. Baca data dari file (ifstream)
bool bacaData(Pelanggan *ant, int *jmlA, Riwayat *rw, int *jmlR) {
    ifstream fa(FILE_ANTREAN.c_str());
    if (!fa.is_open()) return false;

    *jmlA = 0; *jmlR = 0;
    string baris;
    while (getline(fa, baris) && *jmlA < MAKS) {
        baris = trim(baris);
        if (baris.empty()) continue;
        Pelanggan tmp;
        if (isiPelanggan(pecah(baris, '|'), tmp)) { *(ant + *jmlA) = tmp; (*jmlA)++; }
    }
    fa.close();

    ifstream fr(FILE_RIWAYAT.c_str());
    if (fr.is_open()) {
        while (getline(fr, baris) && *jmlR < MAKS) {
            baris = trim(baris);
            if (baris.empty()) continue;
            vector<string> f = pecah(baris, '|');
            Pelanggan tmp;
            if (f.size() >= 7 && isiPelanggan(f, tmp)) {
                Riwayat *r = rw + *jmlR;
                r->pelanggan = tmp; r->loket = f[5]; r->waktu = f[6];
                (*jmlR)++;
            }
        }
        fr.close();
    }
    hitungNomorBerikut(ant, *jmlA, rw, *jmlR);
    catatLog("BACA    antrean=" + to_string(*jmlA) + " riwayat=" + to_string(*jmlR));
    return true;
}

// Tampilkan 10 baris terakhir log aktivitas (fstream mode baca)
void tampilLog() {
    fstream f(FILE_LOG.c_str(), ios::in);
    if (!f.is_open()) { cout << "(log belum ada)\n"; return; }
    vector<string> semua;
    string baris;
    while (getline(f, baris)) semua.push_back(baris);
    f.close();
    cout << "\n=== LOG AKTIVITAS (10 terakhir) ===\n";
    size_t mulai = semua.size() > 10 ? semua.size() - 10 : 0;
    for (size_t i = mulai; i < semua.size(); i++) cout << semua[i] << "\n";
}

// 9. Laporan rekapitulasi
void laporan(Pelanggan *ant, int jmlA, Riwayat *rw, int jmlR) {
    int aktif[JML_LAYANAN] = {0}, selesai[JML_LAYANAN] = {0};
    int totalEstimasi = 0;

    for (Pelanggan *p = ant; p < ant + jmlA; p++) {
        aktif[p->jenisLayanan]++;
        totalEstimasi += DAFTAR_LAYANAN[p->jenisLayanan].estimasi;
    }
    for (Riwayat *r = rw; r < rw + jmlR; r++) selesai[r->pelanggan.jenisLayanan]++;

    cout << "\n=== LAPORAN REKAPITULASI ANTREAN ===\n";
    cout << left << setw(24) << "Jenis Layanan" << setw(16) << "Antrean Aktif"
         << setw(18) << "Telah Dilayani" << "Total\n";
    garis(66, '-');
    for (int i = 0; i < JML_LAYANAN; i++)
        cout << left << setw(24) << DAFTAR_LAYANAN[i].nama << setw(16) << aktif[i]
             << setw(18) << selesai[i] << (aktif[i] + selesai[i]) << "\n";
    garis(66, '-');
    cout << left << setw(24) << "JUMLAH" << setw(16) << jmlA << setw(18) << jmlR
         << (jmlA + jmlR) << "\n\n";
    cout << "Estimasi total waktu tunggu antrean aktif : " << totalEstimasi << " menit\n";
    if (jmlA + jmlR > 0)
        cout << "Persentase pelanggan telah dilayani       : "
             << fixed << setprecision(1) << (100.0 * jmlR / (jmlA + jmlR)) << "%\n";

    string jawab = bacaBaris("\nTampilkan log aktivitas? (y/n) : ");
    if (besar(jawab) == "Y") tampilLog();
}

// =====================================================================
//  PROGRAM UTAMA
// =====================================================================
void tampilMenu() {
    cout << "\n";
    garis(46);
    cout << "     SIMULASI ANTRIAN PELAYANAN - KELOMPOK 10\n";
    garis(46);
    cout << " 1. Tambah Data\n";
    cout << " 2. Tampilkan Data\n";
    cout << " 3. Cari Data\n";
    cout << " 4. Ubah Data\n";
    cout << " 5. Hapus Data\n";
    cout << " 6. Proses Transaksi (Layani Antrean)\n";
    cout << " 7. Simpan Data\n";
    cout << " 8. Baca Data\n";
    cout << " 9. Laporan\n";
    cout << " 0. Keluar\n";
    garis(46, '-');
}

int main() {
    Pelanggan antrean[MAKS];            // array antrean aktif
    Riwayat   riwayat[MAKS];            // array pelanggan telah dilayani
    int jmlAntrean = 0, jmlRiwayat = 0;

    Pelanggan *ptrAntrean = antrean;    // pointer ke array
    Riwayat   *ptrRiwayat = riwayat;

    if (bacaData(ptrAntrean, &jmlAntrean, ptrRiwayat, &jmlRiwayat))
        cout << "[INFO] Data dimuat dari file (" << jmlAntrean << " antrean, "
             << jmlRiwayat << " riwayat).\n";
    else {
        isiDataAwal(ptrAntrean, &jmlAntrean, ptrRiwayat, &jmlRiwayat);
        hitungNomorBerikut(ptrAntrean, jmlAntrean, ptrRiwayat, jmlRiwayat);
        cout << "[INFO] File data belum ada. Data awal (" << jmlAntrean
             << " antrean, " << jmlRiwayat << " riwayat) dimuat.\n";
    }

    int pilih;
    do {
        tampilMenu();
        pilih = bacaAngka("Pilih menu (0-9) : ", 0, 9);
        switch (pilih) {
            case 1: tambahData(ptrAntrean, &jmlAntrean, ptrRiwayat, &jmlRiwayat); break;
            case 2: tampilData(ptrAntrean, jmlAntrean, ptrRiwayat, jmlRiwayat);   break;
            case 3: cariData(ptrAntrean, jmlAntrean, ptrRiwayat, jmlRiwayat);     break;
            case 4: ubahData(ptrAntrean, jmlAntrean);                             break;
            case 5: hapusData(ptrAntrean, &jmlAntrean);                           break;
            case 6: prosesTransaksi(ptrAntrean, &jmlAntrean, ptrRiwayat, &jmlRiwayat); break;
            case 7:
                if (simpanData(ptrAntrean, jmlAntrean, ptrRiwayat, jmlRiwayat))
                    cout << "[OK] Data disimpan ke " << FILE_ANTREAN << " dan " << FILE_RIWAYAT << ".\n";
                else cout << "[!] Gagal menyimpan data.\n";
                break;
            case 8:
                if (bacaData(ptrAntrean, &jmlAntrean, ptrRiwayat, &jmlRiwayat))
                    cout << "[OK] Data dibaca: " << jmlAntrean << " antrean, "
                         << jmlRiwayat << " riwayat.\n";
                else cout << "[!] File " << FILE_ANTREAN << " tidak ditemukan. Simpan data terlebih dahulu.\n";
                break;
            case 9: laporan(ptrAntrean, jmlAntrean, ptrRiwayat, jmlRiwayat); break;
            case 0: {
                string j = bacaBaris("Simpan data sebelum keluar? (y/n) : ");
                if (besar(j) == "Y") {
                    if (simpanData(ptrAntrean, jmlAntrean, ptrRiwayat, jmlRiwayat))
                        cout << "[OK] Data disimpan.\n";
                    else cout << "[!] Gagal menyimpan data.\n";
                }
                cout << "Terima kasih. Program selesai.\n";
                break;
            }
        }
    } while (pilih != 0);

    return 0;
}