#include "Proje.hpp"

namespace okul {

Proje::Proje(const std::string& ad, double agirlik, double raporPuani, double sunumPuani)
    : Degerlendirme(ad, agirlik), raporPuani_(raporPuani), sunumPuani_(sunumPuani) {}

double Proje::puan() const {
    return 0.4 * raporPuani_ + 0.6 * sunumPuani_;
}

std::string Proje::tur() const {
    return "Proje";
}

}
