#include "NotDefteri.hpp"
#include "Algoritmalar.hpp"
#include "HarfNotu.hpp"
#include "NotDefteriHatasi.hpp"
#include "Obek.hpp"
#include "AramaAgaci.hpp"
#include "Odev.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <algorithm>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace okul {

NotDefteri::NotDefteri(NotDefteri&& diger) noexcept {
    *this = std::move(diger);
}

NotDefteri& NotDefteri::operator=(NotDefteri&& diger) noexcept {
    if (this != &diger) {
        ogrenciler_ = std::move(diger.ogrenciler_);
        ogrenciIndeksi_ = std::move(diger.ogrenciIndeksi_);
        dersler_ = std::move(diger.dersler_);
        karneler_ = std::move(diger.karneler_);
        ornekYuklendi_ = std::exchange(diger.ornekYuklendi_, false);
    }
    return *this;
}

void NotDefteri::ogrenciEkle(Ogrenci ogrenci) {
    if (!ogrenci.gecerliMi()) {
        throw std::invalid_argument("Öğrenci numarası 9 rakam olmalı, ad ve soyad boş olamaz.");
    }
    if (ogrenciBul(ogrenci.no())) {
        throw std::invalid_argument("Bu öğrenci numarası zaten kayıtlı.");
    }
    Karne yeniKarne(ogrenci.no());
    Liste<Ogrenci> yeniOgrenci;
    yeniOgrenci.ekleSona(std::move(ogrenci));
    karneler_.push_back(std::move(yeniKarne));
    try {
        ogrenciIndeksi_.ekle(&*yeniOgrenci.begin());
    } catch (...) {
        karneler_.pop_back();
        throw;
    }
    ogrenciler_.sonaTasi(std::move(yeniOgrenci));
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    return ogrenciIndeksi_.bul(no);
}

const Liste<Ogrenci>& NotDefteri::ogrenciler() const {
    return ogrenciler_;
}

void NotDefteri::dersTanimla(const std::string& kod, const std::string& ad, int kredi) {
    if (dersBul(kod)) {
        throw std::invalid_argument("Bu ders kodu zaten tanımlı.");
    }
    dersler_.push_back(std::make_shared<const DersTanimi>(kod, ad, kredi));
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& ders : dersler_) {
        if (ders->kod == kod) {
            return ders;
        }
    }
    return nullptr;
}

const std::vector<std::shared_ptr<const DersTanimi>>& NotDefteri::dersler() const {
    return dersler_;
}

std::size_t NotDefteri::karneSirasi(const std::string& no) const {
    for (std::size_t i = 0; i < karneler_.size(); ++i) {
        if (karneler_[i].ogrenciNo() == no) {
            return i;
        }
    }
    throw OgrenciBulunamadi("Öğrenci bulunamadı.");
}

const Karne& NotDefteri::karne(const std::string& no) const {
    return karneler_[karneSirasi(no)];
}

void NotDefteri::derseKaydet(const std::string& no, const std::string& kod) {
    auto& ogrenciKarnesi = karneler_[karneSirasi(no)];
    auto ders = dersBul(kod);
    if (!ders) {
        throw std::invalid_argument("Ders bulunamadı.");
    }
    ogrenciKarnesi.dersEkle(DersKaydi(std::move(ders)));
}

const DersKaydi& NotDefteri::dersKaydi(const std::string& no, const std::string& kod) const {
    const auto* kayit = karne(no).dersKaydiBul(kod);
    if (!kayit) {
        throw std::invalid_argument("Öğrencinin bu derse kaydı yok.");
    }
    return *kayit;
}

void NotDefteri::degerlendirmeEkle(const std::string& no, const std::string& kod,
                                  std::unique_ptr<Degerlendirme> degerlendirme) {
    auto* kayit = karneler_[karneSirasi(no)].dersKaydiBul(kod);
    if (!kayit) {
        throw std::invalid_argument("Öğrencinin bu derse kaydı yok.");
    }
    *kayit += std::move(degerlendirme);
}

DersRaporu NotDefteri::dersRaporu(const std::string& kod) const {
    auto ders = dersBul(kod);
    if (!ders) {
        throw std::invalid_argument("Ders bulunamadı.");
    }
    DersRaporu rapor{ders->kod, ders->ad};
    double toplam = 0;
    for (const auto& karne : karneler_) {
        const auto* kayit = karne.dersKaydiBul(kod);
        if (!kayit) {
            continue;
        }
        ++rapor.kayitli;
        if (!kayit->agirliklarTamMi()) {
            continue;
        }
        const double ortalama = kayit->ortalama();
        if (rapor.tamamlanan == 0) {
            rapor.enYuksek = rapor.enDusuk = ortalama;
        } else {
            rapor.enYuksek = std::max(rapor.enYuksek, ortalama);
            rapor.enDusuk = std::min(rapor.enDusuk, ortalama);
        }
        ++rapor.tamamlanan;
        toplam += ortalama;
    }
    if (rapor.tamamlanan > 0) {
        rapor.sinifOrtalamasi = toplam / static_cast<double>(rapor.tamamlanan);
    }
    return rapor;
}

std::vector<std::pair<double, std::string>> NotDefteri::onurListesi(std::size_t adet) const {
    std::vector<std::pair<double, std::string>> sonuc;
    if (adet == 0) {
        return sonuc;
    }
    Obek<std::pair<double, std::string>> obek;
    for (const auto& karne : karneler_) {
        if (auto gano = karne.hesaplananGano()) {
            obek.ekle({*gano, karne.ogrenciNo()});
        }
    }
    while (!obek.bosMu() && sonuc.size() < adet) {
        sonuc.push_back(obek.cikar());
    }
    return sonuc;
}

namespace {

struct AlfabetikOgrenci {
    const Ogrenci* ogrenci;
};

bool operator<(AlfabetikOgrenci sol, AlfabetikOgrenci sag) {
    const auto& a = *sol.ogrenci;
    const auto& b = *sag.ogrenci;
    return std::tie(a.soyad(), a.ad(), a.no()) < std::tie(b.soyad(), b.ad(), b.no());
}

}

std::vector<const Ogrenci*> NotDefteri::alfabetikOgrenciler() const {
    AramaAgaci<AlfabetikOgrenci> agac;
    for (const auto& ogrenci : ogrenciler_) {
        agac.ekle({&ogrenci});
    }
    std::vector<const Ogrenci*> sonuc;
    agac.icSira([&](AlfabetikOgrenci kayit) { sonuc.push_back(kayit.ogrenci); });
    return sonuc;
}

std::vector<DersNotu> NotDefteri::tamamlananNotlar(const std::string& kod) const {
    if (!dersBul(kod)) {
        throw std::invalid_argument("Ders bulunamadı.");
    }
    std::vector<DersNotu> notlar;
    for (const auto& karne : karneler_) {
        const auto* kayit = karne.dersKaydiBul(kod);
        if (kayit && kayit->agirliklarTamMi()) {
            const double ortalama = kayit->ortalama();
            notlar.push_back({ogrenciBul(karne.ogrenciNo()), ortalama, harfNotu(ortalama)});
        }
    }
    return notlar;
}

std::vector<DersNotu> NotDefteri::ortalamayaGoreOgrenciler(const std::string& kod) const {
    auto notlar = tamamlananNotlar(kod);
    sirala(notlar, [](const DersNotu& a, const DersNotu& b) {
        if (a.ortalama == b.ortalama) {
            return *a.ogrenci < *b.ogrenci;
        }
        return a.ortalama > b.ortalama;
    });
    return notlar;
}

std::vector<DersNotu> NotDefteri::basarisizOgrenciler(const std::string& kod) const {
    return filtrele(tamamlananNotlar(kod), [](const DersNotu& notu) {
        return notu.harf == "FD" || notu.harf == "FF";
    });
}

HarfDagilimi NotDefteri::harfNotuDagilimi(const std::string& kod) const {
    const auto notlar = tamamlananNotlar(kod);
    HarfDagilimi dagilim{{}, notlar.size()};
    for (const auto* harf : {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD", "FF"}) {
        const auto eslesen = filtrele(notlar, [harf](const DersNotu& notu) {
            return notu.harf == harf;
        });
        dagilim.sayilar.emplace_back(harf, eslesen.size());
    }
    return dagilim;
}

bool NotDefteri::ornekVeriEkle() {
    if (ornekYuklendi_) {
        return false;
    }

    NotDefteri ornek;
    const std::string kerim = "000453752";
    const std::string ece = "000453753";
    const std::string can = "000453754";
    ornek.ogrenciEkle({kerim, "Kerim", "Yılmaz"});
    ornek.ogrenciEkle({ece, "Ece", "Aydın"});
    ornek.ogrenciEkle({can, "Can", "Kaya"});
    ornek.dersTanimla("BILB2001", "Yazılım Geliştirme I", 5);
    ornek.dersTanimla("MAT101", "Matematik I", 4);
    ornek.dersTanimla("BILB2003", "Veri Yapıları", 5);

    for (const auto& ogrenci : ornek.ogrenciler_) {
        if (ogrenciBul(ogrenci.no())) {
            throw std::invalid_argument("Örnek veri yüklenemedi. Kayıtlı öğrenci: " + ogrenci.no());
        }
    }
    for (const auto& ders : ornek.dersler_) {
        if (dersBul(ders->kod)) {
            throw std::invalid_argument("Örnek veri yüklenemedi. Tanımlı ders: " + ders->kod);
        }
    }

    ornek.derseKaydet(kerim, "BILB2001");
    ornek.degerlendirmeEkle(kerim, "BILB2001", std::make_unique<Sinav>("Ara Sınav", 40, 78));
    ornek.degerlendirmeEkle(kerim, "BILB2001", std::make_unique<Odev>("Lab Ödevleri", 20, 90, 1));
    ornek.degerlendirmeEkle(kerim, "BILB2001", std::make_unique<Proje>("Dönem Projesi", 40, 85, 90));
    ornek.derseKaydet(kerim, "MAT101");
    ornek.degerlendirmeEkle(kerim, "MAT101", std::make_unique<Sinav>("Ara Sınav", 40, 70));

    ornek.derseKaydet(ece, "BILB2001");
    ornek.degerlendirmeEkle(ece, "BILB2001", std::make_unique<Proje>("Yazılım Projesi", 100, 90, 90));
    ornek.derseKaydet(ece, "MAT101");
    ornek.degerlendirmeEkle(ece, "MAT101", std::make_unique<Sinav>("Final", 100, 94));
    ornek.derseKaydet(can, "MAT101");
    ornek.degerlendirmeEkle(can, "MAT101", std::make_unique<Sinav>("Final", 100, 35));
    ornek.derseKaydet(can, "BILB2003");
    ornek.degerlendirmeEkle(can, "BILB2003", std::make_unique<Sinav>("Final", 100, 42));

    auto yeniIndeks = ogrenciIndeksi_;
    for (const auto& ogrenci : ornek.ogrenciler_) {
        yeniIndeks.ekle(&ogrenci);
    }

    // Yer ayırma tamamlandıktan sonra yalnızca sahiplik aktarılır.
    dersler_.reserve(dersler_.size() + ornek.dersler_.size());
    karneler_.reserve(karneler_.size() + ornek.karneler_.size());
    for (auto& ders : ornek.dersler_) {
        dersler_.push_back(std::move(ders));
    }
    for (auto& karne : ornek.karneler_) {
        karneler_.push_back(std::move(karne));
    }
    ogrenciler_.sonaTasi(std::move(ornek.ogrenciler_));
    ogrenciIndeksi_ = std::move(yeniIndeks);
    ornekYuklendi_ = true;
    return true;
}

}
