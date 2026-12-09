#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Ogrenci.hpp"
#include "Sinav.hpp"

#include <cassert>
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

int main() {
    ogrenciTestleri();
    sinavTestleri();
    return 0;
}
