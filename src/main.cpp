#include "Ogrenci.hpp"

#include <iostream>

int main() {
    const okul::Ogrenci gecerli("012345678", "Ece", "Yılmaz");
    const okul::Ogrenci gecersiz("01234A678", "Ali", "Kaya");

    std::cout << std::boolalpha;
    std::cout << "Geçerli öğrenci: " << gecerli.gecerliMi() << '\n';
    std::cout << "Geçersiz öğrenci: " << gecersiz.gecerliMi() << '\n';
    return 0;
}
