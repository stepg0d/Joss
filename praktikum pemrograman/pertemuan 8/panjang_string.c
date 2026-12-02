#include <stdio.h>
#include <string.h>

int main(void){
    char kalimat [100] = "Belajar Pemrograman C";
    printf("Kalimat : %s\n", kalimat);
    printf("Panjang String : %zu karakter \n", strlen(kalimat));
    return 0;
}