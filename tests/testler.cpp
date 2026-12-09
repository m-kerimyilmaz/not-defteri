#ifdef NDEBUG
#undef NDEBUG
#endif

#include "HarfNotu.hpp"
#include "Karne.hpp"
#include "Odev.hpp"
#include "Ogrenci.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <cassert>
#include <cmath>
#include <iterator>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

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

void gecersizArgumanBekle(auto islem) {
    try {
        islem();
    } catch (const std::invalid_argument&) {
        return;
    }
    assert(false);
}

void dogrulamaTestleri() {
    const double sonsuz = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    for (double deger : {-0.1, 100.1, sonsuz, -sonsuz, nan}) {
        gecersizArgumanBekle([&] { okul::Sinav("Vize", deger, 75); });
        gecersizArgumanBekle([&] { okul::Sinav("Vize", 40, deger); });
        gecersizArgumanBekle([&] { okul::Odev("Ödev", 20, deger, 0); });
        gecersizArgumanBekle([&] { okul::Proje("Proje", 40, deger, 75); });
        gecersizArgumanBekle([&] { okul::Proje("Proje", 40, 75, deger); });
    }
    assert(okul::Sinav("Vize", 0, 100).puan() == 100);
    assert(okul::Sinav("Final", 100, 0).puan() == 0);
    gecersizArgumanBekle([] { okul::Odev("Ödev", 20, 90, -1); });
    gecersizArgumanBekle([] { okul::DersTanimi("", "Matematik", 3); });
    gecersizArgumanBekle([] { okul::DersTanimi("MAT101", "", 3); });
    gecersizArgumanBekle([] { okul::DersTanimi("MAT101", "Matematik", 0); });
    gecersizArgumanBekle([] { okul::DersTanimi("MAT101", "Matematik", -1); });
    gecersizArgumanBekle([] { okul::DersKaydi(nullptr); });
}

void dersKaydiTestleri() {
    auto ders = std::make_shared<const okul::DersTanimi>("BILB2001", "Yazılım Geliştirme I", 5);
    okul::DersKaydi kayit(ders);
    okul::DersKaydi digerKayit(ders);
    assert(&kayit.ders() == ders.get());
    assert(&digerKayit.ders() == &kayit.ders());
    assert(kayit.ortalama() == 0);
    assert(!kayit.agirliklarTamMi());
    gecersizArgumanBekle([&] { kayit += nullptr; });
    assert(kayit.degerlendirmeSayisi() == 0);

    auto vize = std::make_unique<okul::Sinav>("Vize", 40, 78);
    kayit += std::move(vize);
    assert(!vize);
    assert(kayit.degerlendirme(0).ad() == "Vize");
    assert(!kayit.agirliklarTamMi());
    assert(std::abs(kayit.ortalama() - 31.2) < 1e-9);
    kayit += std::make_unique<okul::Odev>("Ödev", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Proje", 40, 85, 90);
    assert(kayit.degerlendirmeSayisi() == 3);
    assert(digerKayit.degerlendirmeSayisi() == 0);
    assert(kayit.agirliklarTamMi());
    assert(std::abs(kayit.ortalama() - 82.4) < 1e-9);
    kayit += std::make_unique<okul::Sinav>("Ek sınav", 5, 70);
    assert(!kayit.agirliklarTamMi());

    digerKayit += std::make_unique<okul::Sinav>("Vize", 33.3, 80);
    digerKayit += std::make_unique<okul::Sinav>("Final", 66.7000000001, 75);
    assert(digerKayit.agirliklarTamMi());
}

void harfNotuTestleri() {
    const double sinirlar[] = {90, 85, 80, 75, 70, 65, 60, 50};
    const std::string harfler[] = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"};
    for (std::size_t i = 0; i < std::size(sinirlar); ++i) {
        assert(okul::harfNotu(sinirlar[i]) == harfler[i]);
        assert(okul::harfNotu(sinirlar[i] - 0.01) == harfler[i + 1]);
        assert(okul::harfKatsayisi(harfler[i]) == 4.0 - 0.5 * i);
    }
    assert(okul::harfKatsayisi("FF") == 0);
    assert(okul::harfNotu(0) == "FF");
    assert(okul::harfNotu(100) == "AA");
    assert(okul::harfNotu(79.995) == "BB");
    assert(okul::harfNotu(79.994) == "CB");
    gecersizArgumanBekle([] { okul::harfKatsayisi("AB"); });
}

void karneTestleri() {
    okul::Karne karne("000453752");
    assert(karne.ogrenciNo() == "000453752");
    assert(karne.dersKayitlari().empty());
    assert(karne.gano() == 0);

    okul::DersKaydi eksik(std::make_shared<const okul::DersTanimi>("FIZ101", "Fizik", 4));
    eksik += std::make_unique<okul::Sinav>("Vize", 40, 100);
    karne.dersEkle(std::move(eksik));
    assert(karne.gano() == 0);

    okul::DersKaydi yazilim(std::make_shared<const okul::DersTanimi>("BILB2001", "Yazılım Geliştirme I", 5));
    yazilim += std::make_unique<okul::Sinav>("Final", 100, 82.4);
    karne.dersEkle(std::move(yazilim));
    assert(karne.gano() == 3.0);

    okul::DersKaydi matematik(std::make_shared<const okul::DersTanimi>("MAT101", "Matematik", 3));
    matematik += std::make_unique<okul::Sinav>("Final", 100, 90);
    karne.dersEkle(std::move(matematik));
    assert(std::abs(karne.gano() - 3.375) < 1e-9);

    okul::DersKaydi tekrar(std::make_shared<const okul::DersTanimi>("MAT101", "Matematik I", 4));
    gecersizArgumanBekle([&] { karne.dersEkle(std::move(tekrar)); });
    assert(karne.dersKayitlari().size() == 3);
}

int main() {
    ogrenciTestleri();
    sinavTestleri();
    odevTestleri();
    projeTestleri();
    dogrulamaTestleri();
    dersKaydiTestleri();
    harfNotuTestleri();
    karneTestleri();
    return 0;
}
