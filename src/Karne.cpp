#include "Karne.hpp"
#include "HarfNotu.hpp"

#include <stdexcept>
#include <utility>

namespace okul {

Karne::Karne(const std::string& ogrenciNo) : ogrenciNo_(ogrenciNo) {}

const std::string& Karne::ogrenciNo() const {
    return ogrenciNo_;
}

void Karne::dersEkle(DersKaydi&& kayit) {
    for (const auto& mevcut : dersKayitlari_) {
        if (mevcut.ders().kod == kayit.ders().kod) {
            throw std::invalid_argument("Bu ders kodu karnede zaten var.");
        }
    }
    dersKayitlari_.push_back(std::move(kayit));
}

const std::vector<DersKaydi>& Karne::dersKayitlari() const {
    return dersKayitlari_;
}

double Karne::gano() const {
    double toplamPuan = 0;
    double toplamKredi = 0;
    for (const auto& kayit : dersKayitlari_) {
        if (kayit.agirliklarTamMi()) {
            const int kredi = kayit.ders().kredi;
            toplamPuan += harfKatsayisi(harfNotu(kayit.ortalama())) * kredi;
            toplamKredi += kredi;
        }
    }
    if (toplamKredi == 0) {
        return 0;
    }
    return toplamPuan / toplamKredi;
}

}
