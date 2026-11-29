#include <iostream>
 
// Semua fungsi mengasumsikan n >= 0; n negatif dianggap tidak valid.
int hitungDigit(int n) {
    if (n < 0) return -1;
    if (n == 0) return 1;      // angka 0 tetap terdiri dari satu digit
    int banyak = 0;
    while (n > 0) {
        ++banyak;
        n /= 10;
    }
    return banyak;
}
 
int balikDigit(int n) {
    if (n < 0) return -1;
    int balik = 0;
    while (n > 0) {
        balik = balik * 10 + n % 10;
        n /= 10;
    }
    return balik;
}
 
bool palindrom(int n) {
    if (n < 0) return false;
    return n == balikDigit(n);
}
 
int main() {
    int uji[] = {0, 7, 121, 1221, 1000, 111, 12345, -121};
    for (int n : uji) {
        std::cout << "n = " << n << " : ";
        if (n < 0) {
            std::cout << "masukan tidak valid\n";
            continue;
        }
        std::cout << "digit=" << hitungDigit(n)
                  << ", balik=" << balikDigit(n)
                  << ", palindrom=" << (palindrom(n) ? "ya" : "tidak") << '\n';
    }
    return 0;
}
