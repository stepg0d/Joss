#include <stdio.h>
long int factorial(int n)
{
    long int hasil = 1;
    int i;
    for (i = 2; i <= n; i++)
        hasil *= i;
    return hasil;
}
long int permutasi(int n, int r)
{
    return factorial(n) / factorial(n - r);
}
long int kombinasi(int n, int r)
{
    return factorial(n) / (factorial(r) * factorial(n - r));
}
int main()
{
    int n, r;
    printf("Masukkan nilai n: ");
    scanf("%d", &n);
    printf("Masukkan nilai r: ");
    scanf("%d", &r);
    if (n < 0 || r < 0 || r > n)
    {
        printf("Input tidak valid. Syarat: n >= 0, r >= 0, dan r <= n.\n");
        return 1;
    }
    printf("P(%d,%d) = %ld\n", n, r, permutasi(n, r));
    printf("C(%d,%d) = %ld\n", n, r, kombinasi(n, r));
    return 0;
}