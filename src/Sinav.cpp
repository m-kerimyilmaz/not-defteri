#include "Sinav.hpp"

#include <stdexcept>

namespace okul {

Sinav::Sinav(const std::string& ad, double agirlik, double hamPuan)
    : Degerlendirme(ad, agirlik), hamPuan_(hamPuan) {
    if (!yuzlukAraliktaMi(hamPuan)) {
        throw std::invalid_argument("Sınav puanı 0 ile 100 arasında olmalı.");
    }
}

double Sinav::puan() const {
    return hamPuan_;
}

std::string Sinav::tur() const {
    return "Sınav";
}

}
