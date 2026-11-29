#include <stdio.h>
#define N 14
int main() {
    char arr[N][N];
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            arr[i][j] = 'X';
        }
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%c ", *(*(arr + i) + j));
        }
        printf("\n");
    }
    return 0;
}