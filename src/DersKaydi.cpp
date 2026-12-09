#include "DersKaydi.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace okul {

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {
    if (!ders_) {
        throw std::invalid_argument("Ders tanımı boş olamaz.");
    }
}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> degerlendirme) {
    if (!degerlendirme) {
        throw std::invalid_argument("Değerlendirme boş olamaz.");
    }
    degerlendirmeler_.push_back(std::move(degerlendirme));
    return *this;
}

const DersTanimi& DersKaydi::ders() const {
    return *ders_;
}

std::size_t DersKaydi::degerlendirmeSayisi() const {
    return degerlendirmeler_.size();
}

const Degerlendirme& DersKaydi::degerlendirme(std::size_t sira) const {
    return *degerlendirmeler_.at(sira);
}

double DersKaydi::ortalama() const {
    double toplam = 0;
    for (const auto& degerlendirme : degerlendirmeler_) {
        toplam += degerlendirme->puan() * degerlendirme->agirlik() / 100;
    }
    return toplam;
}

bool DersKaydi::agirliklarTamMi() const {
    double toplam = 0;
    for (const auto& degerlendirme : degerlendirmeler_) {
        toplam += degerlendirme->agirlik();
    }
    return std::abs(toplam - 100) < 1e-9;
}

}
