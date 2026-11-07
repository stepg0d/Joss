#include <stdio.h>
int kabisat(int tahun)
{
    if ((tahun % 400 == 0) || (tahun % 4 == 0 && tahun % 100 != 0))
        return 1;
    else
        return 0;
}
long int factorial(int n)
{
    long int hasil = 1;
    int i;
    for (i = 2; i <= n; i++)
        hasil *= i;

    return hasil;
}
int main()
{
    int tahun, n;
    printf("Masukkan tahun: ");
    scanf("%d", &tahun);
    if (kabisat(tahun))
        printf("Tahun %d adalah tahun kabisat.\n", tahun);
    else
        printf("Tahun %d bukan tahun kabisat.\n", tahun);
    printf("\nMasukkan bilangan untuk dihitung faktorialnya: ");
    scanf("%d", &n);
    if (n < 0)
        printf("Faktorial tidak terdefinisi untuk bilangan negatif.\n");
    else
        printf("%d! = %ld\n", n, factorial(n));
    return 0;
}