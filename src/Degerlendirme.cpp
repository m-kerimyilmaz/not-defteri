#include "Degerlendirme.hpp"

namespace okul {

Degerlendirme::Degerlendirme(const std::string& ad, double agirlik)
    : ad_(ad), agirlik_(agirlik) {}

Degerlendirme::~Degerlendirme() = default;

const std::string& Degerlendirme::ad() const {
    return ad_;
}

double Degerlendirme::agirlik() const {
    return agirlik_;
}

}
