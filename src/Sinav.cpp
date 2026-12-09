#include "Sinav.hpp"

namespace okul {

Sinav::Sinav(const std::string& ad, double agirlik, double hamPuan)
    : Degerlendirme(ad, agirlik), hamPuan_(hamPuan) {}

double Sinav::puan() const {
    return hamPuan_;
}

std::string Sinav::tur() const {
    return "Sınav";
}

}
