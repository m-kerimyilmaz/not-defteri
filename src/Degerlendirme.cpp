#include "Degerlendirme.hpp"
#include "NotDefteriHatasi.hpp"

#include <stdexcept>

namespace okul {

Degerlendirme::Degerlendirme(const std::string& ad, double agirlik)
    : ad_(ad), agirlik_(agirlik) {
    if (ad.find_first_not_of(" \t\r\n\f\v") == std::string::npos) {
        throw std::invalid_argument("Değerlendirme adı boş olamaz.");
    }
    if (!yuzlukAraliktaMi(agirlik)) {
        throw AgirlikHatasi("Ağırlık 0 ile 100 arasında olmalı.");
    }
}

bool Degerlendirme::yuzlukAraliktaMi(double deger) {
    return deger >= 0 && deger <= 100;
}

Degerlendirme::~Degerlendirme() = default;

const std::string& Degerlendirme::ad() const {
    return ad_;
}

double Degerlendirme::agirlik() const {
    return agirlik_;
}

}
