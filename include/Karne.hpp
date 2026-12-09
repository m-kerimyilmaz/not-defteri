#ifndef OKUL_KARNE_HPP
#define OKUL_KARNE_HPP

#include "DersKaydi.hpp"

#include <string>
#include <vector>

namespace okul {

class Karne {
public:
    explicit Karne(const std::string& ogrenciNo);

    const std::string& ogrenciNo() const;
    void dersEkle(DersKaydi&& kayit);
    const std::vector<DersKaydi>& dersKayitlari() const;
    double gano() const;

private:
    std::string ogrenciNo_;
    std::vector<DersKaydi> dersKayitlari_;
};

}

#endif
