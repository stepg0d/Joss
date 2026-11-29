#include <stdio.h>

int main(void) {
    /* Modifikasi: pola huruf T */
    int pola[8][8] = {
        {1,1,1,1,1,1,1,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,1,0,0,0,0},
        {0,0,0,0,0,0,0,0}
    };

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++)
            printf("%c", pola[i][j] ? '#' : ' ');
        printf("\n");
    }
    return 0;
}
