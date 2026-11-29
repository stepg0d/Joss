#include <stdio.h>
 
int main(void)
{
    int x = 25;
    int *p = &x;
    int **pp = &p;
 
    printf("Nilai x          : %d\n", x);
    printf("Nilai *p         : %d\n", *p);
    printf("Nilai **pp       : %d\n", **pp);
    printf("Alamat x  (&x)   : %p\n", (void *)&x);
    printf("Isi p            : %p\n", (void *)p);
    printf("Alamat p  (&p)   : %p\n", (void *)&p);
    printf("Isi pp           : %p\n", (void *)pp);
    printf("Alamat pp (&pp)  : %p\n", (void *)&pp);
    return 0;
}
