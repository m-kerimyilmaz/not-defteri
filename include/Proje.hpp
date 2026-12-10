#ifndef OKUL_PROJE_HPP
#define OKUL_PROJE_HPP

#include "Degerlendirme.hpp"

namespace okul {

class Proje : public Degerlendirme {
public:
    Proje(const std::string& ad, double agirlik, double raporPuani, double sunumPuani);

    double puan() const override;
    std::string tur() const override;
    double raporPuani() const;
    double sunumPuani() const;

private:
    double raporPuani_;
    double sunumPuani_;
};

}

#endif
