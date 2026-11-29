#include <stdio.h>
#include <stdlib.h>
#define UKURAN 8      
#define SKALA  8      
#define JML_HURUF 5
static int data_huruf[JML_HURUF][UKURAN][UKURAN] = {
    /* A */
    {{0,1,1,1,1,1,0,0},
     {0,1,0,0,0,1,0,0},
     {0,1,0,0,0,1,0,0},
     {1,1,1,1,1,1,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,0,0,0,0,1,0},
     {0,0,0,0,0,0,0,0}},
    /* B */
    {{1,1,1,1,1,1,0,0},
     {1,0,0,0,0,1,0,0},
     {1,0,0,0,0,1,0,0},
     {1,1,1,1,1,1,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,1,1,1,1,1,0},
     {0,0,0,0,0,0,0,0}},
    /* C */
    {{0,1,1,1,1,1,1,0},
     {1,1,0,0,0,0,0,0},
     {1,1,0,0,0,0,0,0},
     {1,1,0,0,0,0,0,0},
     {1,1,0,0,0,0,0,0},
     {1,1,0,0,0,0,0,0},
     {0,1,1,1,1,1,1,0},
     {0,0,0,0,0,0,0,0}},
    /* D */
    {{1,1,1,1,1,1,0,0},
     {1,1,0,0,0,1,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,0,0,0,0,1,0},
     {1,1,0,0,0,1,1,0},
     {1,1,1,1,1,1,0,0},
     {0,0,0,0,0,0,0,0}},
    /* E */
    {{1,1,1,1,1,1,1,0},
     {1,1,0,0,0,0,0,0},
     {1,1,0,0,0,0,0,0},
     {1,1,1,1,1,1,0,0},
     {1,1,0,0,0,0,0,0},
     {1,1,0,0,0,0,0,0},
     {1,1,1,1,1,1,1,0},
     {0,0,0,0,0,0,0,0}}
};
int main() {
    int i, j, k, l, h;
    int *asal, *salin, *besar;
    int *p, *q;
    int sisi = UKURAN * SKALA;   /* 64 */
    for (h = 0; h < JML_HURUF; h++) {
        asal = &data_huruf[h][0][0];
        salin = (int *) malloc(UKURAN * UKURAN * sizeof(int));
        if (salin == NULL) {
            printf("Alokasi memori gagal!\n");
            return 1;
        }
        p = asal;
        q = salin;
        for (i = 0; i < UKURAN * UKURAN; i++) {
            *q = *p;
            p++;
            q++;
        }
        besar = (int *) calloc(sisi * sisi, sizeof(int));
        if (besar == NULL) {
            printf("Alokasi memori gagal!\n");
            free(salin);
            return 1;
        }
        for (i = 0; i < UKURAN; i++) {
            for (j = 0; j < UKURAN; j++) {
                int nilai = *(salin + i * UKURAN + j);
                for (k = 0; k < SKALA; k++) {
                    for (l = 0; l < SKALA; l++) {
                        *(besar + (i * SKALA + k) * sisi + (j * SKALA + l)) = nilai;
                    }
                }
            }
        }
        printf("Huruf %c (diperbesar %dx)\n", 'A' + h, SKALA);
        for (i = 0; i < sisi; i++) {
            for (j = 0; j < sisi; j++) {
                printf("%c", *(besar + i * sisi + j) ? '#' : ' ');
            }
            printf("\n");
        }
        printf("\n");
        free(salin);
        free(besar);
    }
    return 0;
}