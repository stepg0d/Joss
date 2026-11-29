#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 14
void tampil(int data[], int n) {
    int i;
    int *p;
    printf("Cara 1 (index array)    : ");
    for (i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    p = data;
    printf("Cara 2 (pointer + index): ");
    for (i = 0; i < n; i++) {
        printf("%d ", *(p + i));
    }
    printf("\n");
    printf("Cara 3 (pointer geser)  : ");
    for (p = data; p < data + n; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}
void urutkan(int data[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}
int main() {
    int angka[N];
    int i;
    srand(time(0));
    for (i = 0; i < N; i++) {
        angka[i] = rand() % 999 + 1;
    }
    printf("=== SEBELUM DIURUTKAN ===\n");
    tampil(angka, N);
    urutkan(angka, N);
    printf("\n=== SESUDAH DIURUTKAN ===\n");
    tampil(angka, N);
    return 0;
}