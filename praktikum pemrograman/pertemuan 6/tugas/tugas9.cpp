#include <iostream>
 
// Rekursif: jumlahDigit(n) = (n mod 10) + jumlahDigit(n / 10)
// Kondisi berhenti: n < 10 (satu digit) -> hasilnya n itu sendiri.
// Mengembalikan -1 untuk n negatif.
int jumlahDigit(int n) {
    if (n < 0) return -1;
    if (n < 10) return n;
    return (n % 10) + jumlahDigit(n / 10);
}
 
// Iteratif sebagai pembanding.
int jumlahDigitIteratif(int n) {
    if (n < 0) return -1;
    int jumlah = 0;
    while (n > 0) {
        jumlah += n % 10;
        n /= 10;
    }
    return jumlah;
}
 
int main() {
    int uji[] = {0, 7, 12345, 999, 1000000, -5};
    for (int n : uji) {
        int r = jumlahDigit(n);
        int i = jumlahDigitIteratif(n);
        std::cout << "jumlahDigit(" << n << ") = ";
        if (r < 0) std::cout << "masukan tidak valid";
        else std::cout << r << " (iteratif: " << i << ")";
        std::cout << '\n';
    }
    return 0;
}
