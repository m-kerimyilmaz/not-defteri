#ifndef OKUL_ODEV_HPP
#define OKUL_ODEV_HPP

#include "Degerlendirme.hpp"

namespace okul {

class Odev : public Degerlendirme {
public:
    Odev(const std::string& ad, double agirlik, double hamPuan, int gecikmeGunu);

    double puan() const override;
    std::string tur() const override;
    double hamPuan() const;
    int gecikmeGunu() const;

private:
    double hamPuan_;
    int gecikmeGunu_;
};

}

#endif
