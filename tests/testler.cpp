#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Odev.hpp"
#include "Ogrenci.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <cassert>
#include <cmath>
#include <sstream>

void ogrenciTestleri() {
    const okul::Ogrenci kerim("000453752", "Kerim", "Yılmaz");
    assert(kerim.gecerliMi());
    assert(!okul::Ogrenci("00453752", "Kerim", "Yılmaz").gecerliMi());
    assert(!okul::Ogrenci("0000453752", "Kerim", "Yılmaz").gecerliMi());
    assert(!okul::Ogrenci("00045A752", "Kerim", "Yılmaz").gecerliMi());
    assert(!okul::Ogrenci("000453752", "", "Yılmaz").gecerliMi());

    const okul::Ogrenci ayniNumarali("000453752", "Can", "Kaya");
    const okul::Ogrenci sonraki("000453753", "Ece", "Yılmaz");
    assert(kerim == ayniNumarali);
    assert(kerim != sonraki);
    assert(kerim < sonraki);
    assert(sonraki > kerim);

    std::ostringstream cikti;
    cikti << kerim;
    assert(cikti.str() == "Kerim Yılmaz (000453752)");
}

void sinavTestleri() {
    const okul::Sinav vize("Vize", 40, 85.5);
    assert(vize.ad() == "Vize");
    assert(vize.agirlik() == 40);
    assert(vize.puan() == 85.5);
    assert(vize.tur() == "Sınav");

    const okul::Degerlendirme& degerlendirme = vize;
    assert(degerlendirme.puan() == 85.5);
    assert(degerlendirme.tur() == "Sınav");
}

void odevTestleri() {
    const okul::Odev zamaninda("Ödev", 20, 90, 0);
    const okul::Odev gecikmeli("Ödev", 20, 90, 2);
    const okul::Odev sifirPuanli("Ödev", 20, 15, 2);
    assert(zamaninda.tur() == "Ödev");
    assert(zamaninda.puan() == 90);
    assert(gecikmeli.puan() == 70);
    assert(sifirPuanli.puan() == 0);
}

void projeTestleri() {
    const okul::Proje proje("Proje", 40, 85, 90);
    const okul::Proje ondalikli("Proje", 40, 82.5, 91);
    assert(proje.tur() == "Proje");
    assert(std::abs(proje.puan() - 88) < 1e-9);
    assert(std::abs(ondalikli.puan() - 87.6) < 1e-9);
}

int main() {
    ogrenciTestleri();
    sinavTestleri();
    odevTestleri();
    projeTestleri();
    return 0;
}
