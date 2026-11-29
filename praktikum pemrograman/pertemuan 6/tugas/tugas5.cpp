#include <iostream>
 
// Bilangan prima: bilangan bulat >= 2 yang hanya habis dibagi 1 dan dirinya.
// Cukup periksa pembagi i sampai i * i <= n.
bool prima(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}
 
int main() {
    int uji[] = {-5, 0, 1, 2, 17, 25, 97, 100};
    for (int n : uji) {
        std::cout << "prima(" << n << ") = "
                  << (prima(n) ? "true" : "false") << '\n';
    }
    return 0;
}
