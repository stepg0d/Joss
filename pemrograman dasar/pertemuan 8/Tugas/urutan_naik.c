#include <stdio.h>
#define MAX_SIZE 100
int main() {
    int n, i, j, temp;
    int data[MAX_SIZE];
    do {
        printf("Masukkan banyaknya data (minimal 5): ");
        if (scanf("%d", &n) != 1) {
            printf("Input tidak valid! Masukkan angka bulat.\n");
            while (getchar() != '\n'); 
            n = 0;
            continue;
        }
        if (n < 5) {
            printf("Jumlah data minimal adalah 5! Silakan coba lagi.\n\n");
        } else if (n > MAX_SIZE) {
            printf("Jumlah data maksimal adalah %d! Silakan coba lagi.\n\n", MAX_SIZE);
        }
    } while (n < 5 || n > MAX_SIZE);
    printf("\nMasukkan data:\n");
    for (i = 0; i < n; i++) {
        printf("Data ke-%d: ", i + 1);
        scanf("%d", &data[i]);
    }
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (data[j] > data[j + 1]) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
    printf("\nData terurut (ascending):\n");
    for (i = 0; i < n; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
    return 0;
}