#include "Odev.hpp"
#include "NotDefteriHatasi.hpp"

#include <algorithm>

namespace okul {

Odev::Odev(const std::string& ad, double agirlik, double hamPuan, int gecikmeGunu)
    : Degerlendirme(ad, agirlik), hamPuan_(hamPuan), gecikmeGunu_(gecikmeGunu) {
    if (!yuzlukAraliktaMi(hamPuan)) {
        throw GecersizNot("Ödev puanı 0 ile 100 arasında olmalı.");
    }
    if (gecikmeGunu < 0) {
        throw GecersizNot("Gecikme günü negatif olamaz.");
    }
}

double Odev::puan() const {
    return std::max(0.0, hamPuan_ - 10.0 * gecikmeGunu_);
}

std::string Odev::tur() const {
    return "Ödev";
}

double Odev::hamPuan() const {
    return hamPuan_;
}

int Odev::gecikmeGunu() const {
    return gecikmeGunu_;
}

}
