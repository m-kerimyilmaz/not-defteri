#include "Odev.hpp"
#include "Ogrenci.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <iostream>

int main() {
    const okul::Ogrenci kerim("000453752", "Kerim", "Yılmaz");
    const okul::Ogrenci gecersiz("01234A678", "Ali", "Kaya");
    const okul::Ogrenci ayniNumarali("000453752", "Can", "Kaya");
    const okul::Ogrenci sonraki("000453753", "Ece", "Yılmaz");

    std::cout << std::boolalpha;
    std::cout << kerim << '\n';
    std::cout << "Geçerli: " << kerim.gecerliMi() << '\n';
    std::cout << "Geçersiz: " << gecersiz.gecerliMi() << '\n';
    std::cout << "Eşitlik: " << (kerim == ayniNumarali) << '\n';
    std::cout << "Karşılaştırma: " << (kerim < sonraki) << '\n';

    const okul::Sinav vize("Vize", 40, 85);
    std::cout << vize.ad() << " puanı: " << vize.puan() << '\n';

    const okul::Odev odev("Ödev", 20, 90, 1);
    const okul::Proje proje("Proje", 40, 85, 90);
    std::cout << odev.ad() << " puanı: " << odev.puan() << '\n';
    std::cout << proje.ad() << " puanı: " << proje.puan() << '\n';
    return 0;
}
