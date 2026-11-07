#include <stdio.h>
#include <time.h>
double gettime(void)
{
    return (double)clock() / CLOCKS_PER_SEC;
}
int prima(int n)
{
    int i;
    if (n < 2)
        return 0;
    for (i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }
    return 1;
}
int main()
{
    int n;
    int a;                    
    register int b;            
    unsigned long jumlah = 0;
    double mulai, selesai, waktu_int, waktu_reg;
    const int BATAS = 500000000;
    printf("Masukkan bilangan: ");
    scanf("%d", &n);
    if (prima(n))
        printf("%d adalah bilangan prima.\n", n);
    else
        printf("%d bukan bilangan prima.\n", n);
    jumlah = 0;
    mulai = gettime();
    for (a = 0; a < BATAS; a++)
        jumlah += a % 7;
    selesai = gettime();
    waktu_int = selesai - mulai;
    jumlah = 0;
    mulai = gettime();
    for (b = 0; b < BATAS; b++)
        jumlah += b % 7;
    selesai = gettime();
    waktu_reg = selesai - mulai;
    printf("\nWaktu perulangan dengan variabel int      : %.3f detik\n", waktu_int);
    printf("Waktu perulangan dengan variabel register : %.3f detik\n", waktu_reg);
    if (waktu_reg < waktu_int)
        printf("Variabel register lebih cepat %.3f detik.\n", waktu_int - waktu_reg);
    else
        printf("Variabel register tidak lebih cepat dari int.\n");
    return 0;
}>