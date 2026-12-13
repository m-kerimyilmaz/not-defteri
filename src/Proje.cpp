#include "Proje.hpp"
#include "NotDefteriHatasi.hpp"

namespace okul {

Proje::Proje(const std::string& ad, double agirlik, double raporPuani, double sunumPuani)
    : Degerlendirme(ad, agirlik), raporPuani_(raporPuani), sunumPuani_(sunumPuani) {
    if (!yuzlukAraliktaMi(raporPuani) || !yuzlukAraliktaMi(sunumPuani)) {
        throw GecersizNot("Rapor ve sunum puanları 0 ile 100 arasında olmalı.");
    }
}

double Proje::puan() const {
    return 0.4 * raporPuani_ + 0.6 * sunumPuani_;
}

std::string Proje::tur() const {
    return "Proje";
}

double Proje::raporPuani() const {
    return raporPuani_;
}

double Proje::sunumPuani() const {
    return sunumPuani_;
}

}
