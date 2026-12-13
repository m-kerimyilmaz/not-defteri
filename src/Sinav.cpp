#include "Sinav.hpp"
#include "NotDefteriHatasi.hpp"

namespace okul {

Sinav::Sinav(const std::string& ad, double agirlik, double hamPuan)
    : Degerlendirme(ad, agirlik), hamPuan_(hamPuan) {
    if (!yuzlukAraliktaMi(hamPuan)) {
        throw GecersizNot("Sınav puanı 0 ile 100 arasında olmalı.");
    }
}

double Sinav::puan() const {
    return hamPuan_;
}

std::string Sinav::tur() const {
    return "Sınav";
}

}
