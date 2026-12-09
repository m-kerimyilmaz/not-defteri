#ifndef OKUL_DEGERLENDIRME_HPP
#define OKUL_DEGERLENDIRME_HPP

#include <string>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(const std::string& ad, double agirlik);
    virtual ~Degerlendirme();

    virtual double puan() const = 0;
    virtual std::string tur() const = 0;
    const std::string& ad() const;
    double agirlik() const;

protected:
    static bool yuzlukAraliktaMi(double deger);

private:
    std::string ad_;
    double agirlik_;
};

}

#endif
