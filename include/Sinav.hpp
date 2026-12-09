#ifndef OKUL_SINAV_HPP
#define OKUL_SINAV_HPP

#include "Degerlendirme.hpp"

namespace okul {

class Sinav : public Degerlendirme {
public:
    Sinav(const std::string& ad, double agirlik, double hamPuan);

    double puan() const override;
    std::string tur() const override;

private:
    double hamPuan_;
};

}

#endif
