#include <iostream>
 
// Mengembalikan n! untuk 0 <= n <= 20, atau -1 jika masukan tidak valid.
// 20! = 2432902008176640000 masih muat di long long
// (maks 9223372036854775807), sedangkan 21! sudah melampaui batas.
long long faktorial(int n) {
    if (n < 0 || n > 20) return -1;
    long long hasil = 1;
    for (int i = 2; i <= n; ++i) {
        hasil *= i;
    }
    return hasil;
}
 
int main() {
    int uji[] = {0, 5, 10, 20, 21, -3};
    for (int n : uji) {
        long long f = faktorial(n);
        std::cout << "faktorial(" << n << ") = ";
        if (f < 0) std::cout << "masukan tidak valid\n";
        else std::cout << f << '\n';
    }
    return 0;
}
