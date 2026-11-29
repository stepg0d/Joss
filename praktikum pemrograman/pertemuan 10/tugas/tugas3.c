#include <stdio.h>
 
void tukar(int *a, int *b)
{
    int sementara = *a;
    *a = *b;
    *b = sementara;
}
 
int main(void)
{
    int uji[4][2] = { {5, 10}, {-3, 8}, {100, -100}, {7, 7} };
    int i;
 
    for (i = 0; i < 4; i++) {
        int a = uji[i][0];
        int b = uji[i][1];
 
        printf("Uji %d\n", i + 1);
        printf("  Sebelum : a = %d, b = %d\n", a, b);
        tukar(&a, &b);
        printf("  Sesudah : a = %d, b = %d\n", a, b);
    }
    return 0;
}

