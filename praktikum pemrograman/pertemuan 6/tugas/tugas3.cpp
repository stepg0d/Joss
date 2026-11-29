#include <iostream>
 
// n! untuk 0 <= n <= 20 (batas long long), -1 jika tidak valid.
long long faktorial(int n) {
    if (n < 0 || n > 20) return -1;
    long long hasil = 1;
    for (int i = 2; i <= n; ++i) hasil *= i;
    return hasil;
}
 
// P(n,r) = n! / (n-r)!, valid jika 0 <= r <= n
long long permutasi(int n, int r) {
    if (r < 0 || r > n) return -1;
    long long fn = faktorial(n);
    if (fn < 0) return -1;
    return fn / faktorial(n - r);
}
 
// C(n,r) = n! / (r! (n-r)!), valid jika 0 <= r <= n
long long kombinasi(int n, int r) {
    if (r < 0 || r > n) return -1;
    long long fn = faktorial(n);
    if (fn < 0) return -1;
    return fn / (faktorial(r) * faktorial(n - r));
}
 
void cetak(const char* nama, int n, int r, long long nilai) {
    std::cout << nama << "(" << n << ", " << r << ") = ";
    if (nilai < 0) std::cout << "masukan tidak valid\n";
    else std::cout << nilai << '\n';
}
 
int main() {
    int uji[][2] = {{5, 2}, {10, 3}, {5, 0}, {5, 5}, {3, 5}, {20, 10}};
    for (auto& p : uji) {
        cetak("permutasi", p[0], p[1], permutasi(p[0], p[1]));
        cetak("kombinasi", p[0], p[1], kombinasi(p[0], p[1]));
    }
    return 0;
}
