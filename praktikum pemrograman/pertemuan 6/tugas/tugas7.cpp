#include <iostream>
 
// Mencari yang terbesar dari tiga bilangan tanpa array.
int terbesarTiga(int a, int b, int c) {
    int terbesar = a;
    if (b > terbesar) terbesar = b;
    if (c > terbesar) terbesar = c;
    return terbesar;
}
 
int main() {
    int uji[][3] = {{3, 7, 5}, {9, 2, 4}, {1, 1, 1}, {-5, -2, -9}, {2, 4, 8}};
    for (auto& t : uji) {
        std::cout << "terbesarTiga(" << t[0] << ", " << t[1] << ", " << t[2]
                  << ") = " << terbesarTiga(t[0], t[1], t[2]) << '\n';
    }
    return 0;
}
