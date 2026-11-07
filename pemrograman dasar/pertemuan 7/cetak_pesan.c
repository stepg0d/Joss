#include <stdio.h>
void cetak_pesan (void);
void main ()
{
    int i;
    for (i=1; i<=5; i++){
        printf("pesan ke -%d :",i);
        cetak_pesan();
    }
    getch();
}
void cetak_pesan ()
{
    printf("ini dulu baru itu\n");
}