#include "HarfNotu.hpp"
#include "NotDefteri.hpp"
#include "NotDefteriHatasi.hpp"
#include "Odev.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

std::string satirOku(const char* istem) {
    std::cout << istem;
    std::string satir;
    if (!std::getline(std::cin, satir)) {
        throw std::ios_base::failure("Giriş kapandı.");
    }
    const auto ilk = satir.find_first_not_of(" \t\r\f\v");
    if (ilk == std::string::npos) {
        throw std::invalid_argument("Boş giriş yapılamaz.");
    }
    return satir.substr(ilk, satir.find_last_not_of(" \t\r\f\v") - ilk + 1);
}

template <typename T>
T sayiOku(const char* istem) {
    const auto girdi = satirOku(istem);
    std::istringstream satir(girdi);
    T deger;
    char fazla;
    if (satir >> deger && !(satir >> fazla)) {
        return deger;
    }
    if constexpr (std::is_same_v<T, double>) {
        // Bazı akışlar nan ve inf okuyamaz. Bunları da puan veya ağırlık denetimine ilet.
        char* son;
        const double sayi = std::strtod(girdi.c_str(), &son);
        if (son == girdi.data() + girdi.size() && !std::isfinite(sayi)) {
            return sayi;
        }
    }
    throw std::invalid_argument("Geçerli bir sayı girin.");
}

void ogrenciEkle(okul::NotDefteri& defter) {
    const auto no = satirOku("Öğrenci numarası: ");
    const auto ad = satirOku("Adı: ");
    const auto soyad = satirOku("Soyadı: ");
    defter.ogrenciEkle({no, ad, soyad});
    std::cout << "Öğrenci eklendi.\n";
}

void dersTanimla(okul::NotDefteri& defter) {
    const auto kod = satirOku("Ders kodu: ");
    const auto ad = satirOku("Ders adı: ");
    const int kredi = sayiOku<int>("Kredi: ");
    defter.dersTanimla(kod, ad, kredi);
    std::cout << "Ders tanımlandı.\n";
}

void derseKaydet(okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu() || defter.dersler().empty()) {
        std::cout << "Kayıt için önce en az bir öğrenci ve bir ders ekleyin.\n";
        return;
    }
    std::cout << "Öğrenciler\n";
    for (const auto& ogrenci : defter.ogrenciler()) {
        std::cout << "  " << ogrenci << '\n';
    }
    std::cout << "Dersler\n";
    for (const auto& ders : defter.dersler()) {
        std::cout << "  " << ders->kod << " - " << ders->ad << '\n';
    }
    const auto no = satirOku("Öğrenci numarası: ");
    const auto kod = satirOku("Ders kodu: ");
    defter.derseKaydet(no, kod);
    std::cout << "Ders kaydı oluşturuldu.\n";
}

void agirlikUyarisi(const okul::DersKaydi& kayit) {
    std::cout << "Değerlendirmeler henüz tamamlanmadı. Kalan ağırlık: %" << kayit.kalanAgirlik() << '\n';
}

void notGir(okul::NotDefteri& defter) {
    const auto no = satirOku("Öğrenci numarası: ");
    const auto kod = satirOku("Ders kodu: ");
    const auto& kayit = defter.dersKaydi(no, kod);
    std::cout << "Mevcut toplam ağırlık: %" << kayit.toplamAgirlik()
              << " | Kalan ağırlık: %" << kayit.kalanAgirlik() << '\n';
    std::cout << "1) Sınav\n2) Ödev\n3) Proje\n";
    const int tur = sayiOku<int>("Değerlendirme türü: ");
    if (tur < 1 || tur > 3) {
        throw std::invalid_argument("Değerlendirme türü 1, 2 veya 3 olmalı.");
    }
    const auto ad = satirOku("Değerlendirme adı: ");
    const double agirlik = sayiOku<double>("Ağırlık (%): ");
    kayit.ekAgirligiKontrolEt(agirlik);
    std::unique_ptr<okul::Degerlendirme> notGirdisi;
    if (tur == 3) {
        const double rapor = sayiOku<double>("Rapor puanı: ");
        const double sunum = sayiOku<double>("Sunum puanı: ");
        notGirdisi = std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
    } else {
        const double hamPuan = sayiOku<double>("Ham puan: ");
        if (tur == 1) {
            notGirdisi = std::make_unique<okul::Sinav>(ad, agirlik, hamPuan);
        } else {
            const int gun = sayiOku<int>("Gecikme günü: ");
            notGirdisi = std::make_unique<okul::Odev>(ad, agirlik, hamPuan, gun);
        }
    }
    defter.degerlendirmeEkle(no, kod, std::move(notGirdisi));
    std::cout << "Not eklendi.\n";
    if (!kayit.agirliklarTamMi()) {
        agirlikUyarisi(kayit);
    }
}

void ganoGoster(const okul::Karne& karne) {
    if (auto gano = karne.hesaplananGano()) {
        std::cout << "GANO: " << std::fixed << std::setprecision(2) << *gano
                  << std::defaultfloat << std::setprecision(6) << '\n';
    } else {
        std::cout << "GANO: Henüz hesaplanmadı.\n";
    }
}

void ogrencileriListele(const okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        std::cout << "Kayıtlı öğrenci yok.\n";
    }
    for (const auto& ogrenci : defter.ogrenciler()) {
        std::cout << ogrenci << '\n';
    }
}

void dersleriListele(const okul::NotDefteri& defter) {
    if (defter.dersler().empty()) {
        std::cout << "Tanımlı ders yok.\n";
    }
    for (const auto& ders : defter.dersler()) {
        std::cout << ders->kod << " - " << ders->ad << " (" << ders->kredi << " kredi)\n";
    }
}

void ogrenciAra(const okul::NotDefteri& defter) {
    const auto* ogrenci = defter.ogrenciBul(satirOku("Öğrenci numarası: "));
    if (!ogrenci) {
        std::cout << "Öğrenci bulunamadı.\n";
        return;
    }
    const auto& karne = defter.karne(ogrenci->no());
    std::cout << *ogrenci << "\nDers sayısı: " << karne.dersKayitlari().size() << '\n';
    ganoGoster(karne);
}

void onurListesiGoster(const okul::NotDefteri& defter) {
    const int adet = sayiOku<int>("Kaç öğrenci gösterilsin? ");
    if (adet < 0) {
        throw std::invalid_argument("Öğrenci sayısı negatif olamaz.");
    }
    const auto liste = defter.onurListesi(static_cast<std::size_t>(adet));
    if (liste.empty()) {
        std::cout << "Gösterilecek öğrenci yok.\n";
    }
    std::size_t sira = 1;
    for (const auto& [gano, no] : liste) {
        std::cout << sira++ << ") " << *defter.ogrenciBul(no) << " | GANO: "
                  << std::fixed << std::setprecision(2) << gano
                  << std::defaultfloat << std::setprecision(6) << '\n';
    }
}

void alfabetikListeGoster(const okul::NotDefteri& defter) {
    const auto liste = defter.alfabetikOgrenciler();
    if (liste.empty()) {
        std::cout << "Kayıtlı öğrenci yok.\n";
    }
    for (const auto* ogrenci : liste) {
        std::cout << *ogrenci << '\n';
    }
}

void karneGoster(const okul::NotDefteri& defter) {
    const auto no = satirOku("Öğrenci numarası: ");
    const auto& karne = defter.karne(no);
    std::cout << "\nKarne - " << *defter.ogrenciBul(no) << '\n';
    if (karne.dersKayitlari().empty()) {
        std::cout << "Henüz ders kaydı yok.\n";
    }
    for (const auto& kayit : karne.dersKayitlari()) {
        const auto& ders = kayit.ders();
        std::cout << '\n' << ders.kod << " - " << ders.ad << " (" << ders.kredi << " kredi)\n";
        if (kayit.degerlendirmeSayisi() == 0) {
            std::cout << "Henüz not girilmedi.\n";
            continue;
        }
        for (std::size_t i = 0; i < kayit.degerlendirmeSayisi(); ++i) {
            const auto& notGirdisi = kayit.degerlendirme(i);
            std::cout << "  " << notGirdisi.tur() << " - " << notGirdisi.ad()
                      << " | Ağırlık: %" << notGirdisi.agirlik() << " | Puan: " << notGirdisi.puan();
            if (const auto* odev = dynamic_cast<const okul::Odev*>(&notGirdisi)) {
                std::cout << " | Ham puan: " << odev->hamPuan() << " | Gecikme: " << odev->gecikmeGunu() << " gün";
            }
            std::cout << '\n';
        }
        const double ortalama = kayit.ortalama();
        if (!kayit.agirliklarTamMi()) {
            agirlikUyarisi(kayit);
            std::cout << "Geçici ortalama: " << ortalama << "\nKesin harf notu henüz belirlenmedi.\n";
            continue;
        }
        std::cout << "Ortalama: " << ortalama << " (" << okul::harfNotu(ortalama) << ")\n";
    }
    ganoGoster(karne);
}

void dersRaporuGoster(const okul::NotDefteri& defter) {
    const auto rapor = defter.dersRaporu(satirOku("Ders kodu: "));
    std::cout << '\n' << rapor.kod << " - " << rapor.ad
              << "\nKayıtlı öğrenci sayısı: " << rapor.kayitli
              << "\nOrtalaması tamamlanmış öğrenci sayısı: " << rapor.tamamlanan << '\n';
    if (rapor.tamamlanan == 0) {
        std::cout << "İstatistik için yeterli veri yok.\n";
        return;
    }
    std::cout << "Sınıf ortalaması: " << rapor.sinifOrtalamasi
              << "\nEn yüksek ortalama: " << rapor.enYuksek
              << "\nEn düşük ortalama: " << rapor.enDusuk << '\n';
}

void dersNotlariniGoster(const std::vector<okul::DersNotu>& notlar, const char* bosMesaji) {
    if (notlar.empty()) {
        std::cout << bosMesaji << '\n';
    }
    for (const auto& notu : notlar) {
        std::cout << *notu.ogrenci << " | Ortalama: " << notu.ortalama << " (" << notu.harf << ")\n";
    }
}

void harfDagilimiGoster(const okul::NotDefteri& defter) {
    const auto kod = satirOku("Ders kodu: ");
    const auto dagilim = defter.harfNotuDagilimi(kod);
    std::cout << "Harf Notu Dağılımı - " << kod << '\n';
    if (dagilim.toplam == 0) {
        std::cout << "Tamamlanmış ders kaydı yok.\n";
    }
    for (const auto& [harf, adet] : dagilim.sayilar) {
        std::cout << harf << " | " << std::string(adet, '*') << " (" << adet << ")\n";
    }
    std::cout << "Toplam: " << dagilim.toplam << " öğrenci\n";
}

}

int main() {
    okul::NotDefteri defter;
    while (true) {
        std::cout << "\n====== NotDefteri ======\n"
                     "1) Öğrenci ekle\n2) Ders tanımla\n3) Derse kaydet\n4) Not gir\n"
                     "5) Karne göster\n6) Ders raporu\n7) Örnek veri yükle\n"
                     "8) Öğrencileri listele\n9) Dersleri listele\n10) Öğrenci ara\n"
                     "11) Onur listesi\n12) Alfabetik öğrenci listesi\n"
                     "13) Ortalamaya göre öğrenci listesi\n14) Başarısız öğrenciler\n"
                     "15) Harf notu dağılımı\n0) Çıkış\n";
        try {
            switch (sayiOku<int>("Seçiminiz: ")) {
                case 1: ogrenciEkle(defter); break;
                case 2: dersTanimla(defter); break;
                case 3: derseKaydet(defter); break;
                case 4: notGir(defter); break;
                case 5: karneGoster(defter); break;
                case 6: dersRaporuGoster(defter); break;
                case 7:
                    std::cout << (defter.ornekVeriEkle() ? "Örnek veri yüklendi.\n" : "Örnek veri zaten yüklü.\n");
                    break;
                case 8: ogrencileriListele(defter); break;
                case 9: dersleriListele(defter); break;
                case 10: ogrenciAra(defter); break;
                case 11: onurListesiGoster(defter); break;
                case 12: alfabetikListeGoster(defter); break;
                case 13:
                    dersNotlariniGoster(defter.ortalamayaGoreOgrenciler(satirOku("Ders kodu: ")),
                                        "Tamamlanmış ders kaydı yok.");
                    break;
                case 14:
                    dersNotlariniGoster(defter.basarisizOgrenciler(satirOku("Ders kodu: ")),
                                        "Başarısız öğrenci yok.");
                    break;
                case 15: harfDagilimiGoster(defter); break;
                case 0: return 0;
                default: std::cout << "Geçersiz menü seçeneği.\n";
            }
        } catch (const okul::NotDefteriHatasi& hata) {
            std::cout << "Hata: " << hata.what() << '\n';
        } catch (const std::invalid_argument& hata) {
            std::cout << "Hata: " << hata.what() << '\n';
        } catch (const std::ios_base::failure&) {
            std::cout << "\nGiriş kapandı.\n";
            return 0;
        }
    }
}
