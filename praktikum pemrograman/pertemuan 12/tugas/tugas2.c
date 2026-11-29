#include <stdio.h>

struct Waktu {
    int jam, menit, detik;
};

int valid(struct Waktu w) {
    return w.jam >= 0 && w.jam <= 23 &&
           w.menit >= 0 && w.menit <= 59 &&
           w.detik >= 0 && w.detik <= 59;
}

long keDetik(struct Waktu w) {
    return w.jam * 3600L + w.menit * 60L + w.detik;
}

struct Waktu selisih(struct Waktu awal, struct Waktu akhir) {
    long d = keDetik(akhir) - keDetik(awal);
    struct Waktu hasil;

    hasil.jam = (int)(d / 3600);
    hasil.menit = (int)((d % 3600) / 60);
    hasil.detik = (int)(d % 60);
    return hasil;
}

int main(void) {
    struct Waktu w1, w2, s;

    printf("Waktu pertama (jam menit detik): ");
    if (scanf("%d %d %d", &w1.jam, &w1.menit, &w1.detik) != 3 || !valid(w1)) {
        printf("Waktu tidak valid.\n");
        return 1;
    }
    printf("Waktu kedua   (jam menit detik): ");
    if (scanf("%d %d %d", &w2.jam, &w2.menit, &w2.detik) != 3 || !valid(w2)) {
        printf("Waktu tidak valid.\n");
        return 1;
    }
    if (keDetik(w2) < keDetik(w1)) {
        printf("Waktu kedua tidak boleh lebih awal daripada waktu pertama.\n");
        return 1;
    }

    s = selisih(w1, w2);
    printf("Selisih: %d jam %d menit %d detik\n", s.jam, s.menit, s.detik);
    return 0;
}

