#include <stdio.h>
#define N 10
int main() {
    int data[N];         
    int *p = data;       
    int i;
    int jumlah = 0;
    float rata;
    printf("Masukkan %d bilangan integer:\n", N);
    for (i = 0; i < N; i++) {
        printf("Data ke-%d: ", i + 1);
        scanf("%d", p + i);
    }
    printf("\nIsi Array:\n");
    for (i = 0; i < N; i++) {
        printf("%d ", *(p + i));
    }
    printf("\n\n");
    for (p = data; p < data + N; p++) {
        jumlah += *p;
    }
    rata = (float) jumlah / N;
    printf("Jumlah data   : %d\n", jumlah);
    printf("Rata-rata     : %.2f\n", rata);
    return 0;
}