#ifdef NDEBUG
#undef NDEBUG
#endif

#include "Algoritmalar.hpp"
#include "AramaAgaci.hpp"
#include "HarfNotu.hpp"
#include "Karne.hpp"
#include "Liste.hpp"
#include "NotDefteri.hpp"
#include "NotDefteriHatasi.hpp"
#include "Odev.hpp"
#include "Ogrenci.hpp"
#include "Obek.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <cassert>
#include <cmath>
#include <functional>
#include <iterator>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

void listeTestleri() {
    okul::Liste<int> liste;
    assert(liste.bosMu() && liste.boyut() == 0 && liste.begin() == liste.end());
    liste.ekleSona(1);
    assert(!liste.bosMu() && liste.boyut() == 1 && *liste.begin() == 1);
    auto ilk = liste.begin();
    assert(++ilk == liste.end());
    liste.ekleSona(2);
    liste.ekleSona(3);
    assert(liste.boyut() == 3);
    for (int& deger : liste) {
        deger *= 2;
    }
    const auto& sabit = liste;
    static_assert(std::is_same_v<decltype(*sabit.begin()), const int&>);
    int beklenen = 2;
    for (int deger : sabit) {
        assert(deger == beklenen);
        beklenen += 2;
    }
    assert(beklenen == 8);

    okul::Liste<int> tasinan(std::move(liste));
    assert(liste.bosMu() && liste.begin() == liste.end());
    liste.ekleSona(9);
    assert(*liste.begin() == 9);
    liste = std::move(tasinan);
    assert(tasinan.bosMu() && tasinan.begin() == tasinan.end());
    tasinan.ekleSona(10);
    liste.sonaTasi(std::move(tasinan));
    liste.ekleSona(12);
    assert(liste.boyut() == 5 && tasinan.bosMu());
    auto it = liste.begin();
    for (int deger : {2, 4, 6, 10, 12}) {
        assert(it != liste.end() && *it == deger);
        ++it;
    }
    assert(it == liste.end());
}

template <typename Hata>
void hataBekle(auto islem) {
    try {
        islem();
    } catch (const Hata&) {
        return;
    }
    assert(false);
}

void gecersizArgumanBekle(auto islem) {
    hataBekle<std::invalid_argument>(islem);
}

void ogrenciTestleri() {
    const okul::Ogrenci kerim("000453752", "Kerim", "Yılmaz");
    assert(kerim.gecerliMi());
    gecersizArgumanBekle([] { okul::Ogrenci("00453752", "Kerim", "Yılmaz"); });
    gecersizArgumanBekle([] { okul::Ogrenci("0000453752", "Kerim", "Yılmaz"); });
    gecersizArgumanBekle([] { okul::Ogrenci("00045A752", "Kerim", "Yılmaz"); });

    for (const auto* bos : {"", "  ", "\t "}) {
        gecersizArgumanBekle([&] { okul::Ogrenci("000453752", bos, "Ak"); });
        gecersizArgumanBekle([&] { okul::Ogrenci("000453752", "Can", bos); });
    }
    assert(okul::Ogrenci("000000001", "Ali Can", "Ak").gecerliMi());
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
    assert(gecikmeli.hamPuan() == 90 && gecikmeli.gecikmeGunu() == 2);
    assert(sifirPuanli.puan() == 0);
}

void projeTestleri() {
    const okul::Proje proje("Proje", 40, 85, 90);
    const okul::Proje ondalikli("Proje", 40, 82.5, 91);
    assert(proje.tur() == "Proje");
    assert(proje.raporPuani() == 85 && proje.sunumPuani() == 90);
    assert(std::abs(proje.puan() - 88) < 1e-9);
    assert(std::abs(ondalikli.puan() - 87.6) < 1e-9);
}

void dogrulamaTestleri() {
    const double sonsuz = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const okul::DersKaydi kayit(std::make_shared<const okul::DersTanimi>("MAT", "Matematik", 3));
    for (double deger : {-0.1, 100.1, sonsuz, -sonsuz, nan}) {
        hataBekle<okul::AgirlikHatasi>([&] { kayit.ekAgirligiKontrolEt(deger); });
        hataBekle<okul::AgirlikHatasi>([&] { okul::Sinav("Vize", deger, 75); });
        hataBekle<okul::GecersizNot>([&] { okul::Sinav("Vize", 40, deger); });
        hataBekle<okul::GecersizNot>([&] { okul::Odev("Ödev", 20, deger, 0); });
        hataBekle<okul::GecersizNot>([&] { okul::Proje("Proje", 40, deger, 75); });
        hataBekle<okul::GecersizNot>([&] { okul::Proje("Proje", 40, 75, deger); });
    }
    assert(okul::Sinav("Vize", 0, 100).puan() == 100);
    assert(okul::Sinav("Final", 100, 0).puan() == 0);
    hataBekle<okul::GecersizNot>([] { okul::Odev("Ödev", 20, 90, -1); });
    gecersizArgumanBekle([] { okul::Sinav("", 40, 75); });
    gecersizArgumanBekle([] { okul::Proje("  ", 40, 75, 80); });
    gecersizArgumanBekle([] { okul::DersTanimi("", "Matematik", 3); });
    gecersizArgumanBekle([] { okul::DersTanimi("MAT101", "", 3); });
    gecersizArgumanBekle([] { okul::DersTanimi("  ", "Matematik", 3); });
    gecersizArgumanBekle([] { okul::DersTanimi("MAT101", "  ", 3); });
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
    hataBekle<okul::AgirlikHatasi>([&] { kayit += std::make_unique<okul::Sinav>("Ek sınav", 5, 70); });
    assert(kayit.agirliklarTamMi() && kayit.degerlendirmeSayisi() == 3);

    digerKayit += std::make_unique<okul::Sinav>("Vize", 33.3, 80);
    digerKayit += std::make_unique<okul::Sinav>("Final", 66.7000000001, 75);
    assert(digerKayit.agirliklarTamMi());
    assert(digerKayit.kalanAgirlik() == 0);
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
    hataBekle<std::logic_error>([&] { karne.dersEkle(std::move(yazilim)); });
    assert(karne.dersKayitlari().size() == 2);
    assert(karne.gano() == 3.0);

    okul::DersKaydi matematik(std::make_shared<const okul::DersTanimi>("MAT101", "Matematik", 3));
    matematik += std::make_unique<okul::Sinav>("Final", 100, 90);
    karne.dersEkle(std::move(matematik));
    assert(std::abs(karne.gano() - 3.375) < 1e-9);

    okul::DersKaydi tekrar(std::make_shared<const okul::DersTanimi>("MAT101", "Matematik I", 4));
    gecersizArgumanBekle([&] { karne.dersEkle(std::move(tekrar)); });
    assert(karne.dersKayitlari().size() == 3);
    assert(karne.dersKaydiBul("MAT101")->ders().kredi == 3);
    const auto& sabit = karne;
    assert(std::abs(sabit.dersKaydiBul("BILB2001")->ortalama() - 82.4) < 1e-9);
    assert(!sabit.dersKaydiBul("YOK") && !karne.dersKaydiBul("YOK"));
}

void notDefteriTestleri() {
    okul::NotDefteri defter;
    const okul::Ogrenci ece("000000001", "Ece", "Kaya");
    const okul::Ogrenci can("000000002", "Can", "Ak");
    assert(!defter.ogrenciBul(ece.no()));
    gecersizArgumanBekle([&] { defter.ogrenciEkle({"12", "Ece", "Kaya"}); });
    gecersizArgumanBekle([&] { defter.ogrenciEkle({ece.no(), "Ece", ""}); });
    assert(defter.ogrenciler().bosMu());
    defter.ogrenciEkle(ece);
    defter.ogrenciEkle(can);
    gecersizArgumanBekle([&] { defter.ogrenciEkle(ece); });
    assert(defter.ogrenciler().boyut() == 2);
    assert(defter.ogrenciBul(ece.no())->ad() == "Ece");
    assert(defter.karne(can.no()).dersKayitlari().empty());
    hataBekle<okul::OgrenciBulunamadi>([&] { defter.karne("YOK"); });
    hataBekle<okul::OgrenciBulunamadi>([&] { defter.dersKaydi("YOK", "MAT"); });

    hataBekle<okul::OgrenciBulunamadi>([&] {
        defter.degerlendirmeEkle("YOK", "MAT", std::make_unique<okul::Sinav>("Final", 100, 80));
    });
    hataBekle<okul::NotDefteriHatasi>([&] { defter.karne("YOK"); });
    hataBekle<okul::NotDefteriHatasi>([] { okul::Sinav("Final", 100, -1); });
    hataBekle<okul::NotDefteriHatasi>([] { okul::Sinav("Final", -1, 80); });

    assert(!defter.dersBul("MAT"));
    defter.dersTanimla("MAT", "Matematik", 4);
    gecersizArgumanBekle([&] { defter.dersTanimla("MAT", "Farklı", 1); });
    assert(defter.dersler().size() == 1 && defter.dersBul("MAT")->kredi == 4);
    hataBekle<okul::OgrenciBulunamadi>([&] { defter.derseKaydet("YOK", "MAT"); });
    gecersizArgumanBekle([&] { defter.derseKaydet(ece.no(), "YOK"); });
    gecersizArgumanBekle([&] { defter.dersKaydi(can.no(), "MAT"); });
    gecersizArgumanBekle([&] {
        defter.degerlendirmeEkle(can.no(), "MAT", std::make_unique<okul::Sinav>("Final", 100, 80));
    });
    defter.derseKaydet(ece.no(), "MAT");
    defter.derseKaydet(can.no(), "MAT");
    gecersizArgumanBekle([&] { defter.derseKaydet(can.no(), "MAT"); });
    assert(&defter.dersKaydi(can.no(), "MAT").ders() == &defter.dersKaydi(ece.no(), "MAT").ders());
    defter.degerlendirmeEkle(ece.no(), "MAT", std::make_unique<okul::Sinav>("Final", 100, 80));
    assert(defter.dersKaydi(can.no(), "MAT").degerlendirmeSayisi() == 0);
    const auto& matematik = defter.dersKaydi(ece.no(), "MAT");
    assert(matematik.ortalama() == 80 && okul::harfNotu(matematik.ortalama()) == "BB");
    assert(defter.karne(ece.no()).gano() == 3);

    const auto& kayit = defter.dersKaydi(can.no(), "MAT");
    defter.degerlendirmeEkle(can.no(), "MAT", std::make_unique<okul::Sinav>("Vize", 37.5, 80));
    assert(kayit.toplamAgirlik() == 37.5 && kayit.kalanAgirlik() == 62.5);
    gecersizArgumanBekle([&] { defter.degerlendirmeEkle(can.no(), "MAT", nullptr); });
    hataBekle<okul::GecersizNot>([&] {
        defter.degerlendirmeEkle(can.no(), "MAT", std::make_unique<okul::Sinav>("Final", 62.5, -1));
    });
    hataBekle<okul::AgirlikHatasi>([&] {
        defter.degerlendirmeEkle(can.no(), "MAT", std::make_unique<okul::Sinav>("Fazla", 62.50000001, 90));
    });
    assert(kayit.degerlendirmeSayisi() == 1 && kayit.degerlendirme(0).ad() == "Vize");
    assert(kayit.toplamAgirlik() == 37.5 && kayit.ortalama() == 30);
    defter.degerlendirmeEkle(can.no(), "MAT", std::make_unique<okul::Sinav>("Final", 62.5, 80));
    assert(kayit.agirliklarTamMi() && kayit.kalanAgirlik() == 0 && kayit.ortalama() == 80);
}

void raporTestleri() {
    okul::NotDefteri defter;
    gecersizArgumanBekle([&] { defter.dersRaporu("YOK"); });
    defter.dersTanimla("MAT", "Matematik", 3);
    assert(defter.dersRaporu("MAT").kayitli == 0);
    for (const auto* no : {"000000001", "000000002", "000000003"}) {
        defter.ogrenciEkle({no, "Deniz", "Ak"});
        defter.derseKaydet(no, "MAT");
    }
    defter.degerlendirmeEkle("000000003", "MAT", std::make_unique<okul::Sinav>("Vize", 50, 100));
    const auto eksik = defter.dersRaporu("MAT");
    assert(eksik.kayitli == 3 && eksik.tamamlanan == 0);
    defter.degerlendirmeEkle("000000001", "MAT", std::make_unique<okul::Sinav>("Final", 100, 80));
    defter.degerlendirmeEkle("000000002", "MAT", std::make_unique<okul::Sinav>("Vize", 50, 40));
    defter.degerlendirmeEkle("000000002", "MAT", std::make_unique<okul::Sinav>("Final", 50, 80));
    const auto rapor = defter.dersRaporu("MAT");
    assert(rapor.kod == "MAT" && rapor.ad == "Matematik");
    assert(rapor.kayitli == 3 && rapor.tamamlanan == 2);
    assert(rapor.sinifOrtalamasi == 70 && rapor.enDusuk == 60 && rapor.enYuksek == 80);
}

void dersListesiTestleri() {
    okul::NotDefteri defter;
    gecersizArgumanBekle([&] { defter.ortalamayaGoreOgrenciler("YOK"); });
    gecersizArgumanBekle([&] { defter.basarisizOgrenciler("YOK"); });
    gecersizArgumanBekle([&] { defter.harfNotuDagilimi("YOK"); });

    defter.dersTanimla("MAT", "Matematik", 4);
    assert(defter.ortalamayaGoreOgrenciler("MAT").empty());
    assert(defter.basarisizOgrenciler("MAT").empty());
    const auto bos = defter.harfNotuDagilimi("MAT");
    assert(bos.toplam == 0 && bos.sayilar.size() == 9);
    for (const auto& grup : bos.sayilar) {
        assert(grup.second == 0);
    }

    // Eşit ortalamalı öğrencileri numara sırasının tersinde kaydet.
    for (const auto* no : {"000000003", "000000002", "000000001", "000000004", "000000005"}) {
        defter.ogrenciEkle({no, "Deniz", "Ak"});
        defter.derseKaydet(no, "MAT");
    }
    auto sinavEkle = [&](const char* no, double agirlik, double puan) {
        defter.degerlendirmeEkle(no, "MAT", std::make_unique<okul::Sinav>("Sınav", agirlik, puan));
    };
    sinavEkle("000000003", 100, 59.996);
    sinavEkle("000000002", 100, 59.996);
    sinavEkle("000000001", 100, 49.994);
    sinavEkle("000000004", 100, 49.996);
    sinavEkle("000000005", 50, 80);

    // MAT ortalaması en düşük öğrencinin başka bir dersteki notu GANO'sunu yükseltir.
    defter.dersTanimla("FIZ", "Fizik", 8);
    defter.derseKaydet("000000001", "FIZ");
    defter.degerlendirmeEkle("000000001", "FIZ", std::make_unique<okul::Sinav>("Final", 100, 95));
    defter.ogrenciEkle({"000000006", "Can", "Kaya"});
    defter.derseKaydet("000000006", "FIZ");
    defter.degerlendirmeEkle("000000006", "FIZ", std::make_unique<okul::Sinav>("Final", 100, 30));
    assert(defter.karne("000000001").gano() > defter.karne("000000002").gano());

    const auto liste = defter.ortalamayaGoreOgrenciler("MAT");
    assert(liste.size() == 4);
    assert(liste[0].ogrenci->no() == "000000002" && liste[0].harf == "DD");
    assert(liste[1].ogrenci->no() == "000000003");
    assert(liste[2].ogrenci->no() == "000000004" && liste[2].harf == "FD");
    assert(liste[3].ogrenci->no() == "000000001" && liste[3].harf == "FF");
    assert(std::abs(liste[3].ortalama - 49.994) < 1e-9);
    const auto basarisiz = defter.basarisizOgrenciler("MAT");
    assert(basarisiz.size() == 2);
    assert(basarisiz[0].ogrenci == liste[3].ogrenci && basarisiz[1].ogrenci == liste[2].ogrenci);

    const auto dagilim = defter.harfNotuDagilimi("MAT");
    const std::vector<std::pair<std::string, std::size_t>> beklenen{
        {"AA", 0}, {"BA", 0}, {"BB", 0}, {"CB", 0}, {"CC", 0},
        {"DC", 0}, {"DD", 2}, {"FD", 1}, {"FF", 1}
    };
    assert(dagilim.sayilar == beklenen && dagilim.toplam == liste.size());
    std::size_t toplam = 0;
    for (const auto& grup : dagilim.sayilar) {
        toplam += grup.second;
    }
    assert(toplam == dagilim.toplam);

    sinavEkle("000000005", 50, 0);
    const auto guncel = defter.ortalamayaGoreOgrenciler("MAT");
    assert(guncel.size() == 5 && guncel.back().ortalama == 40);
    assert(defter.basarisizOgrenciler("MAT").size() == 3);
    const auto yeniDagilim = defter.harfNotuDagilimi("MAT");
    assert(yeniDagilim.toplam == 5 && yeniDagilim.sayilar.back().second == 2);
}

void ornekVeriTestleri() {
    okul::NotDefteri defter;
    defter.ogrenciEkle({"000000001", "Deniz", "Ak"});
    defter.dersTanimla("FIZ", "Fizik", 2);
    defter.derseKaydet("000000001", "FIZ");
    defter.degerlendirmeEkle("000000001", "FIZ", std::make_unique<okul::Sinav>("Final", 100, 90));
    assert(defter.ornekVeriEkle());
    assert(!defter.ornekVeriEkle());
    for (const auto& ogrenci : defter.ogrenciler()) {
        assert(defter.ogrenciBul(ogrenci.no()) == &ogrenci);
    }
    assert(defter.ogrenciler().boyut() == 4 && defter.dersler().size() == 4);
    assert(defter.karne("000000001").gano() == 4);
    const auto& yazilim = defter.dersKaydi("000453752", "BILB2001");
    assert(yazilim.degerlendirmeSayisi() == 3);
    assert(std::abs(yazilim.ortalama() - 82.4) < 1e-9 && okul::harfNotu(yazilim.ortalama()) == "BB");
    assert(defter.karne("000453752").gano() == 3);
    assert(defter.dersRaporu("MAT101").kayitli == 3 && defter.dersRaporu("MAT101").tamamlanan == 2);
    assert(defter.karne("000453754").gano() == 0);

    okul::NotDefteri cakisanDers;
    cakisanDers.dersTanimla("BILB2003", "Mevcut ders", 1);
    gecersizArgumanBekle([&] { cakisanDers.ornekVeriEkle(); });
    assert(!cakisanDers.ogrenciBul("000453752"));
    assert(cakisanDers.ogrenciler().bosMu() && cakisanDers.dersler().size() == 1);
    assert(cakisanDers.dersBul("BILB2003")->ad == "Mevcut ders");
    okul::NotDefteri cakisanOgrenci;
    cakisanOgrenci.ogrenciEkle({"000453754", "Başka", "Öğrenci"});
    gecersizArgumanBekle([&] { cakisanOgrenci.ornekVeriEkle(); });
    assert(!cakisanOgrenci.ogrenciBul("000453752"));
    assert(cakisanOgrenci.ogrenciBul("000453754") == &*cakisanOgrenci.ogrenciler().begin());
    assert(cakisanOgrenci.ogrenciler().boyut() == 1 && cakisanOgrenci.dersler().empty());
    assert(cakisanOgrenci.ogrenciBul("000453754")->ad() == "Başka");

    const auto* ece = defter.ogrenciBul("000453753");
    okul::NotDefteri tasinan(std::move(defter));
    assert(!tasinan.ornekVeriEkle() && tasinan.ogrenciBul("000453753") == ece);
    assert(defter.ornekVeriEkle());
    defter = std::move(tasinan);
    assert(!defter.ornekVeriEkle() && defter.ogrenciBul("000453753") == ece);
    assert(tasinan.ornekVeriEkle());
    assert(tasinan.ogrenciBul("000453753") != ece);
}

void obekTestleri() {
    okul::Obek<int> obek;
    assert(obek.bosMu());
    try { obek.tepe(); assert(false); } catch (const std::out_of_range&) {}
    try { obek.cikar(); assert(false); } catch (const std::out_of_range&) {}
    obek.ekle(1);
    assert(obek.tepe() == 1 && obek.cikar() == 1);
    for (int deger : {2, 8, 1, 4, 8}) {
        obek.ekle(deger);
    }
    assert(obek.boyut() == 5);
    for (int beklenen : {8, 8, 4, 2, 1}) {
        assert(obek.cikar() == beklenen);
    }

    okul::NotDefteri defter;
    defter.ornekVeriEkle();
    defter.ogrenciEkle({"000999999", "Ali", "Ak"});
    defter.derseKaydet("000999999", "MAT101");
    assert(defter.onurListesi(0).empty());
    auto sonuc = defter.onurListesi(10);
    assert(sonuc.size() == 3);
    assert(sonuc[0].first == 4 && sonuc[1].first == 3);
    assert(sonuc[2].first == 0 && sonuc[2].second == "000453754");
    defter.degerlendirmeEkle("000999999", "MAT101", std::make_unique<okul::Sinav>("Final", 100, 99));
    sonuc = defter.onurListesi(1);
    assert(sonuc.size() == 1 && sonuc[0].second == "000999999");
}

void agacTestleri() {
    okul::AramaAgaci<int> agac;
    std::vector<int> sonuc;
    auto topla = [&](int sayi) { sonuc.push_back(sayi); };
    agac.icSira(topla);
    assert(sonuc.empty());
    agac.ekle(4);
    agac.icSira(topla);
    assert(sonuc == std::vector<int>{4});
    for (int sayi : {2, 6, 1, 3, 5}) {
        agac.ekle(sayi);
    }
    sonuc.clear();
    agac.icSira(topla);
    assert((sonuc == std::vector<int>{1, 2, 3, 4, 5, 6}));

    okul::NotDefteri defter;
    defter.ogrenciEkle({"000000001", "Can", "Çelik"});
    assert(defter.alfabetikOgrenciler().size() == 1);
    defter.ogrenciEkle({"000000004", "Can", "Ak"});
    defter.ogrenciEkle({"000000003", "Can", "Ak"});
    defter.ogrenciEkle({"000000002", "Ali", "Ak"});
    auto liste = defter.alfabetikOgrenciler();
    assert(liste.size() == 4);
    assert(liste[0]->no() == "000000002" && liste[1]->no() == "000000003");
    assert(liste[2]->no() == "000000004" && liste[3]->no() == "000000001");
    assert(*liste[3] < *liste[0]);
}

void hashTestleri() {
    okul::NotDefteri defter;
    okul::HashTablosu tablo;
    assert(!tablo.bul("100000000"));
    const auto ilkKova = std::hash<std::string>{}("100000000") % 8;
    // İlk iki kaydı aynı başlangıç kovasına yerleştir.
    for (int i = 0; defter.ogrenciler().boyut() < 32; ++i) {
        auto no = std::to_string(100000000 + i);
        if (defter.ogrenciler().boyut() == 1 && std::hash<std::string>{}(no) % 8 != ilkKova) {
            continue;
        }
        defter.ogrenciEkle({no, "Can", "Ak"});
        const auto* ogrenci = defter.ogrenciBul(no);
        assert(ogrenci && tablo.ekle(ogrenci));
        assert(!tablo.ekle(ogrenci));
    }
    okul::NotDefteri tasinan(std::move(defter));
    okul::NotDefteri hedef;
    hedef = std::move(tasinan);
    for (const auto& ogrenci : hedef.ogrenciler()) {
        assert(tablo.bul(ogrenci.no()) == &ogrenci);
        assert(hedef.ogrenciBul(ogrenci.no()) == &ogrenci);
    }
    assert(!tablo.bul("999999999"));
}

void algoritmaTestleri() {
    std::vector<int> sayilar;
    auto cift = [](int sayi) { return sayi % 2 == 0; };
    okul::sirala(sayilar, std::less<int>{});
    assert(sayilar.empty() && okul::filtrele(sayilar, cift).empty());
    sayilar = {4};
    okul::sirala(sayilar, std::greater<int>{});
    assert(sayilar == std::vector<int>{4});
    assert(okul::filtrele(sayilar, cift) == sayilar);

    sayilar = {3, 2, 1, 2};
    assert((okul::filtrele(sayilar, cift) == std::vector<int>{2, 2}));
    assert(okul::filtrele(sayilar, [](int n) { return n < 0; }).empty());
    assert((sayilar == std::vector<int>{3, 2, 1, 2}));
    okul::sirala(sayilar, std::less<int>{});
    assert((sayilar == std::vector<int>{1, 2, 2, 3}));
    okul::sirala(sayilar, std::greater<int>{});
    assert((sayilar == std::vector<int>{3, 2, 2, 1}));

    std::vector<std::string> adlar{"Can", "Ece", "Su"};
    const auto uzunAdlar = okul::filtrele(adlar, [](const auto& ad) { return ad.size() > 2; });
    assert((uzunAdlar == std::vector<std::string>{"Can", "Ece"}));
    assert(okul::filtrele(adlar, [](const auto& ad) { return !ad.empty(); }) == adlar);
    assert((adlar == std::vector<std::string>{"Can", "Ece", "Su"}));
    okul::sirala(adlar, [](const auto& a, const auto& b) { return a.size() < b.size(); });
    assert((adlar == std::vector<std::string>{"Su", "Can", "Ece"}));
}

int main() {
    algoritmaTestleri();
    hashTestleri();
    agacTestleri();
    obekTestleri();
    ornekVeriTestleri();
    raporTestleri();
    dersListesiTestleri();
    notDefteriTestleri();
    listeTestleri();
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
