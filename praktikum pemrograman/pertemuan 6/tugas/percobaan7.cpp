#include <iostream>
 
// Aturan Gregorian: kabisat jika habis dibagi 4 tetapi tidak habis
// dibagi 100, atau jika habis dibagi 400.
bool kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}
 
int main() {
    int uji[] = {2024, 2023, 1900, 2000};
    for (int tahun : uji) {
        std::cout << "kabisat(" << tahun << ") = "
                  << (kabisat(tahun) ? "true" : "false") << '\n';
    }
    return 0;
}
