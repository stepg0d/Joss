#include <iostream>
 
void fungsiOtomatis() {
    int hitung = 0;          // dibuat ulang setiap pemanggilan
    ++hitung;
    std::cout << "otomatis: hitung = " << hitung << '\n';
}
 
void fungsiStatic() {
    static int hitung = 0;   // hanya diinisialisasi sekali
    ++hitung;
    std::cout << "static  : hitung = " << hitung << '\n';
}
 
int main() {
    for (int i = 1; i <= 5; ++i) {
        std::cout << "Pemanggilan ke-" << i << '\n';
        fungsiOtomatis();
        fungsiStatic();
    }
    return 0;
}
