#include <stdio.h>
double suhu(float t, char s, char d)
{
    double k = 0;
    switch(s) {
        case 'C':
            if (d == 'R')
                k = (4.0 / 5.0) * t; 
            else if (d == 'F')
                k = (9.0 / 5.0) * t + 32;
            break;
        case 'R':
            if (d == 'C')
                k = (5.0 / 4.0) * t;
            else if (d == 'F')
                k = (9.0 / 4.0) * t + 32;
            break;
        case 'F':
            if (d == 'C')
                k = (5.0 / 9.0) * (t - 32);
            else if (d == 'R')
                k = (4.0 / 9.0) * (t - 32);
            break;
    }
    return k;
}
int main()
{
    float t;
    char s, d, yes = 'y';
    while(yes == 'y') {
        printf("Masukkan suhu (contoh: 100): ");
        scanf("%f", &t);
        printf("Masukkan satuan asal (C, R, F): ");
        scanf(" %c", &s);
        printf("Masukkan satuan tujuan (C, R, F): ");
        scanf(" %c", &d);
        printf("Hasil konversi suhu = %.2f\n", suhu(t, s, d));
        printf("Coba lagi? (y/n): ");
        scanf(" %c", &yes);
        puts("\n\n");
    }
    return 0;
}