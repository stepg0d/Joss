#include <stdio.h>
#define MAX_N 1000
int main() {
    int n, i, j;
    int P[MAX_N + 1]; 
    printf("Masukkan batas atas n (maksimal %d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX_N) {
        printf("Input tidak valid! Masukkan bilangan bulat antara 2 sampai %d.\n", MAX_N);
        return 1;
    }
    for (i = 0; i <= n; i++) {
        P[i] = 0;
    }
    printf("\nBilangan prima sampai %d:\n", n);
    i = 2;
    while (i <= n) {
        if (P[i] == 0) {
            printf("%d ", i);
        }
        j = 1;
        while (i * j < n) {
            P[i * j] = 1;
            j++;
        }
        i++;
    }
    printf("\n");
    return 0;
}