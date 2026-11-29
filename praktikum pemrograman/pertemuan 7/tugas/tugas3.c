#include <stdio.h>

int main(void) {
    const char *nama[4] = {"Ahmad", "Adang", "Dani", "Edi"};
    int nilai[4][3] = {
        {81, 90, 62},
        {50, 83, 87},
        {89, 55, 65},
        {77, 70, 92}
    };

    printf("%-3s %-8s %-8s %-11s %-8s %-10s\n",
           "No", "Nama", "Bahasa", "Matematika", "Digital", "Rata-rata");
    for (int i = 0; i < 4; i++) {
        int jumlah = 0;
        for (int j = 0; j < 3; j++)
            jumlah += nilai[i][j];
        printf("%-3d %-8s %-8d %-11d %-8d %-10.2f\n",
               i + 1, nama[i], nilai[i][0], nilai[i][1], nilai[i][2],
               jumlah / 3.0);
    }
    return 0;
}
