#include <stdio.h>
 
#define JUMLAH 12
 
void urutkan(float *data, int n)
{
    int i, j;
    float sementara;
 
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (*(data + j) > *(data + j + 1)) {
                sementara = *(data + j);
                *(data + j) = *(data + j + 1);
                *(data + j + 1) = sementara;
            }
        }
    }
}
 
int main(void)
{
    float data[JUMLAH] = {12.5f, 3.75f, 9.2f, 18.6f, 1.4f, 7.9f,
                          15.3f, 4.8f, 10.1f, 2.6f, 13.7f, 6.3f};
    float *p;
    int i;
 
    printf("Data sebelum diurutkan:\n");
    for (i = 0; i < JUMLAH; i++)
        printf("%6.2f", data[i]);
    printf("\n");
 
    urutkan(data, JUMLAH);
 
    printf("\nData setelah diurutkan (menggunakan indeks):\n");
    for (i = 0; i < JUMLAH; i++)
        printf("%6.2f", data[i]);
    printf("\n");
 
    printf("\nData setelah diurutkan (menggunakan pointer):\n");
    for (p = data; p < data + JUMLAH; p++)
        printf("%6.2f", *p);
    printf("\n");
 
    return 0;
}