#ifndef OKUL_KARNE_HPP
#define OKUL_KARNE_HPP

#include "DersKaydi.hpp"

#include <optional>
#include <string>
#include <vector>

namespace okul {

class Karne {
public:
    explicit Karne(const std::string& ogrenciNo);
    Karne(Karne&&) noexcept = default;
    Karne& operator=(Karne&&) noexcept = default;

    const std::string& ogrenciNo() const;
    void dersEkle(DersKaydi&& kayit);
    DersKaydi* dersKaydiBul(const std::string& kod);
    const DersKaydi* dersKaydiBul(const std::string& kod) const;
    const std::vector<DersKaydi>& dersKayitlari() const;
    std::optional<double> hesaplananGano() const;
    double gano() const;

private:
    std::string ogrenciNo_;
    std::vector<DersKaydi> dersKayitlari_;
};

}

#endif
