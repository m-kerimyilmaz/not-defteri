#ifndef OKUL_HASHTABLOSU_HPP
#define OKUL_HASHTABLOSU_HPP

#include "Ogrenci.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace okul {

class HashTablosu {
public:
    bool ekle(const Ogrenci* ogrenci);
    const Ogrenci* bul(const std::string& no) const;

private:
    using Kova = std::vector<const Ogrenci*>;
    std::vector<Kova> kovalar_;
    std::size_t boyut_ = 0;
};

}

#endif
