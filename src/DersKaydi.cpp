#include "DersKaydi.hpp"
#include "NotDefteriHatasi.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace okul {
namespace {

constexpr double agirlikToleransi = 1e-9;

}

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
    ekAgirligiKontrolEt(degerlendirme->agirlik());
    degerlendirmeler_.push_back(std::move(degerlendirme));
    return *this;
}

const DersTanimi& DersKaydi::ders() const {
    if (!ders_) {
        throw std::logic_error("Taşınmış ders kaydının ders tanımı yok.");
    }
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

double DersKaydi::toplamAgirlik() const {
    double toplam = 0;
    for (const auto& degerlendirme : degerlendirmeler_) {
        toplam += degerlendirme->agirlik();
    }
    return toplam;
}

double DersKaydi::kalanAgirlik() const {
    const double kalan = 100 - toplamAgirlik();
    return kalan < agirlikToleransi ? 0 : kalan;
}

void DersKaydi::ekAgirligiKontrolEt(double agirlik) const {
    if (!(agirlik >= 0 && agirlik <= 100)) {
        throw AgirlikHatasi("Ağırlık 0 ile 100 arasında olmalı.");
    }
    if ((toplamAgirlik() + agirlik) - 100 >= agirlikToleransi) {
        throw AgirlikHatasi("Girilen ağırlık kalan ağırlığı aşıyor. Toplam en fazla %100 olabilir.");
    }
}

bool DersKaydi::agirliklarTamMi() const {
    return std::abs(toplamAgirlik() - 100) < agirlikToleransi;
}

}
