#include "HarfNotu.hpp"
#include "Karne.hpp"
#include "Odev.hpp"
#include "Ogrenci.hpp"
#include "Proje.hpp"
#include "Sinav.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <utility>

int main() {
    const okul::Ogrenci kerim("000453752", "Kerim", "Yılmaz");
    okul::Karne karne(kerim.no());
    auto ders = std::make_shared<const okul::DersTanimi>("BILB2001", "Yazılım Geliştirme I", 5);
    okul::DersKaydi kayit(ders);
    kayit += std::make_unique<okul::Sinav>("Vize", 40, 78);
    kayit += std::make_unique<okul::Odev>("Ödev", 20, 90, 1);
    kayit += std::make_unique<okul::Proje>("Proje", 40, 85, 90);
    karne.dersEkle(std::move(kayit));

    std::cout << kerim << '\n';
    for (const auto& dersKaydi : karne.dersKayitlari()) {
        const auto& tanim = dersKaydi.ders();
        std::cout << tanim.kod << " - " << tanim.ad << " (" << tanim.kredi << " kredi)\n";
        for (std::size_t i = 0; i < dersKaydi.degerlendirmeSayisi(); ++i) {
            const auto& degerlendirme = dersKaydi.degerlendirme(i);
            std::cout << degerlendirme.ad() << ": " << degerlendirme.puan() << '\n';
        }
        if (!dersKaydi.agirliklarTamMi()) {
            std::cout << "Uyarı: Değerlendirme ağırlıklarının toplamı %100 olmalı.\n";
        }
        const double ortalama = dersKaydi.ortalama();
        std::cout << "Ortalama: " << ortalama << " (" << okul::harfNotu(ortalama) << ")\n";
    }
    std::cout << "GANO: " << std::fixed << std::setprecision(2) << karne.gano() << '\n';
    return 0;
}
