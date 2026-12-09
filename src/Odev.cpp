#include "Odev.hpp"

#include <algorithm>

namespace okul {

Odev::Odev(const std::string& ad, double agirlik, double hamPuan, int gecikmeGunu)
    : Degerlendirme(ad, agirlik), hamPuan_(hamPuan), gecikmeGunu_(gecikmeGunu) {}

double Odev::puan() const {
    return std::max(0.0, hamPuan_ - 10.0 * gecikmeGunu_);
}

std::string Odev::tur() const {
    return "Ödev";
}

}
