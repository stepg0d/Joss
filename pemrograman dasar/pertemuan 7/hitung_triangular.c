#include <stdio.h>
void hitung_triangular (int n)
{
 int i , jumlah = 0;
 for (i=1, i<=n; ++i;)
 jumlah=jumlah + i;
 printf("jumlah triangular %d adalah %d\n,n, jumlah");
}
void main ()
{
    hitung_triangular(10);
    hitung_triangular(20);
    hitung_triangular(50);
}