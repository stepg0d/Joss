#include <cmath>
#include <iostream>
 
// Valid jika semua sisi positif dan memenuhi ketaksamaan segitiga:
// a + b > c, a + c > b, b + c > a.
bool validSegitiga(double a, double b, double c) {
    if (a <= 0 || b <= 0 || c <= 0) return false;
    return (a + b > c) && (a + c > b) && (b + c > a);
}
 
// Jenis menurut panjang sisi.
const char* jenisSegitiga(double a, double b, double c) {
    if (a == b && b == c) return "sama sisi";
    if (a == b || b == c || a == c) return "sama kaki";
    return "sembarang";
}
 
// Pemeriksaan tambahan: siku-siku menurut teorema Pythagoras.
bool sikuSiku(double a, double b, double c) {
    const double eps = 1e-9;
    return std::fabs(a * a + b * b - c * c) < eps ||
           std::fabs(a * a + c * c - b * b) < eps ||
           std::fabs(b * b + c * c - a * a) < eps;
}
 
int main() {
    double uji[][3] = {{3, 4, 5}, {5, 5, 5}, {5, 5, 8}, {6, 7, 9},
                       {1, 2, 3}, {-1, 2, 2}};
    for (auto& s : uji) {
        std::cout << "validSegitiga(" << s[0] << ", " << s[1] << ", " << s[2]
                  << ") = ";
        if (!validSegitiga(s[0], s[1], s[2])) {
            std::cout << "tidak valid\n";
        } else {
            std::cout << "valid, " << jenisSegitiga(s[0], s[1], s[2]);
            if (sikuSiku(s[0], s[1], s[2])) std::cout << ", siku-siku";
            std::cout << '\n';
        }
    }
    return 0;
}
