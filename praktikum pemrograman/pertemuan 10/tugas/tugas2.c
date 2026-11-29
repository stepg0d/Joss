#include <stdio.h>
 
#define BARIS 12
#define KOLOM 12
 
int main(void)
{
    char papan[BARIS][KOLOM];
    int i, j;
 
    for (i = 0; i < BARIS; i++)
        for (j = 0; j < KOLOM; j++)
            *(*(papan + i) + j) = 'X';
 
    for (i = 0; i < BARIS; i++) {
        for (j = 0; j < KOLOM; j++)
            printf("%c ", *(*(papan + i) + j));
        printf("\n");
    }
    return 0;
}
