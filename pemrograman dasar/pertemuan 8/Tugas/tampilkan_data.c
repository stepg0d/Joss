#include <stdio.h>
#define SIZE 8
int main() {
    int data[SIZE] = {7, 8, 4, 2, 9, 3, 1, 6};
    int sorted[SIZE];
    int i, j, temp;
    printf("Data awal:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n\n");
    printf("Angka genap saja:\n");
    for (i = 0; i < SIZE; i++) {
        if (data[i] % 2 == 0) {
            printf("%d ", data[i]);
        }
    }
    printf("\n\n");
    int max = data[0];
    for (i = 1; i < SIZE; i++) {
        if (data[i] > max) {
            max = data[i];
        }
    }
    printf("Angka terbesar:\n%d\n\n", max);

    for (i = 0; i < SIZE; i++) {
        sorted[i] = data[i];
    }
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - 1 - i; j++) {
            if (sorted[j] > sorted[j + 1]) {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    printf("Urut dari kecil:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", sorted[i]);
    }
    printf("\n\n");
    int sum = 0;
    for (i = 0; i < SIZE; i++) {
        sum += data[i];
    }
    double rata_rata = (double)sum / SIZE;
    printf("Rata-rata:\n%.2f\n\n", rata_rata);
    double median = (sorted[SIZE / 2 - 1] + sorted[SIZE / 2]) / 2.0;
    printf("Nilai tengah (median):\n%.2f\n", median);
    return 0;
}