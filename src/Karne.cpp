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
    if (dersKaydiBul(kayit.ders().kod)) {
        throw std::invalid_argument("Bu ders kodu karnede zaten var.");
    }
    dersKayitlari_.push_back(std::move(kayit));
}

DersKaydi* Karne::dersKaydiBul(const std::string& kod) {
    for (auto& kayit : dersKayitlari_) {
        if (kayit.ders().kod == kod) {
            return &kayit;
        }
    }
    return nullptr;
}

const DersKaydi* Karne::dersKaydiBul(const std::string& kod) const {
    for (const auto& kayit : dersKayitlari_) {
        if (kayit.ders().kod == kod) {
            return &kayit;
        }
    }
    return nullptr;
}

const std::vector<DersKaydi>& Karne::dersKayitlari() const {
    return dersKayitlari_;
}

double Karne::gano() const {
    return hesaplananGano().value_or(0.0);
}

std::optional<double> Karne::hesaplananGano() const {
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
        return std::nullopt;
    }
    return toplamPuan / toplamKredi;
}

}
