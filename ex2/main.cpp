#include "analise.hpp"
#include <iostream>
#include <iomanip>

int main() {
    saldo_t s = {
         4.f,  9.f, -6.f,
        -3.f, 11.f, -8.f,
         5.f,  7.f, -2.f
    };

    std::cout << std::fixed
              << std::setprecision(3);

    std::cout << "movimento: "
              << maior_movimento(s) << "\n";
    std::cout << "giro:      "
              << giro_medio(s)      << "\n";

    auto norm = normalizar(s);
    std::cout << "norm[4]:   "
              << norm[4] << "\n";

    auto intensos = dias_intensos(s);
    std::cout << "intensos:  "
              << intensos.size() << "\n";

    std::cout << "inversoes: "
              << inversoes(s) << "\n";
}
