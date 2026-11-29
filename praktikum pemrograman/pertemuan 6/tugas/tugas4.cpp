#include <cmath>
#include <iomanip>
#include <iostream>
 
// Satuan: 'C' = Celsius, 'F' = Fahrenheit, 'R' = Reaumur.
// Konversi dilakukan lewat Celsius sebagai perantara.
// Mengembalikan NaN jika satuan tidak dikenal.
double konversiSuhu(double suhu, char asal, char tujuan) {
    double celsius;
    switch (asal) {
        case 'C': celsius = suhu; break;
        case 'F': celsius = (suhu - 32.0) * 5.0 / 9.0; break;
        case 'R': celsius = suhu * 5.0 / 4.0; break;
        default: return std::nan("");
    }
    switch (tujuan) {
        case 'C': return celsius;
        case 'F': return celsius * 9.0 / 5.0 + 32.0;
        case 'R': return celsius * 4.0 / 5.0;
        default: return std::nan("");
    }
}
 
int main() {
    struct Uji { double suhu; char asal; char tujuan; };
    Uji uji[] = {
        {100.0, 'C', 'F'}, {100.0, 'C', 'R'}, {32.0, 'F', 'C'},
        {80.0, 'R', 'C'}, {-40.0, 'C', 'F'}, {50.0, 'K', 'C'}
    };
    std::cout << std::fixed << std::setprecision(2);
    for (const Uji& u : uji) {
        double h = konversiSuhu(u.suhu, u.asal, u.tujuan);
        std::cout << "konversiSuhu(" << u.suhu << ", " << u.asal << ", "
                  << u.tujuan << ") = ";
        if (std::isnan(h)) std::cout << "satuan tidak valid\n";
        else std::cout << h << '\n';
    }
    return 0;
}
