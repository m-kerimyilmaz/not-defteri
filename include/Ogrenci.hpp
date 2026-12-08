#ifndef OKUL_OGRENCI_HPP
#define OKUL_OGRENCI_HPP

#include <compare>
#include <iosfwd>
#include <string>

namespace okul {

class Ogrenci {
public:
    Ogrenci(const std::string& no, const std::string& ad, const std::string& soyad);

    const std::string& no() const;
    const std::string& ad() const;
    const std::string& soyad() const;
    bool gecerliMi() const;

    bool operator==(const Ogrenci& diger) const;
    std::strong_ordering operator<=>(const Ogrenci& diger) const;
    friend std::ostream& operator<<(std::ostream& cikti, const Ogrenci& ogrenci);

private:
    std::string no_;
    std::string ad_;
    std::string soyad_;
};

}

#endif
