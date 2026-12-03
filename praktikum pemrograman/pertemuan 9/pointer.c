#include <stdio.h>
int main (void)
{
    int x = 2002;
    int y;
    int *px = NULL;

    px = &x;
    y= *px;

    printf("Alamat x : %p", (void * )&x);

    return 0;
}