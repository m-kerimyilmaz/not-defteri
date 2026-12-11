#include "Ogrenci.hpp"

#include <ostream>
#include <stdexcept>

namespace okul {

Ogrenci::Ogrenci(const std::string& no, const std::string& ad, const std::string& soyad)
    : no_(no), ad_(ad), soyad_(soyad) {
    if (!gecerliMi()) {
        throw std::invalid_argument("Öğrenci numarası 9 rakam olmalı, ad ve soyad boş olamaz.");
    }
}

const std::string& Ogrenci::no() const {
    return no_;
}

const std::string& Ogrenci::ad() const {
    return ad_;
}

const std::string& Ogrenci::soyad() const {
    return soyad_;
}

bool Ogrenci::gecerliMi() const {
    const char* bosluklar = " \t\r\n\f\v";
    if (no_.size() != 9 || ad_.find_first_not_of(bosluklar) == std::string::npos ||
        soyad_.find_first_not_of(bosluklar) == std::string::npos) {
        return false;
    }

    for (char karakter : no_) {
        if (karakter < '0' || karakter > '9') {
            return false;
        }
    }
    return true;
}

bool Ogrenci::operator==(const Ogrenci& diger) const {
    return no_ == diger.no_;
}

std::strong_ordering Ogrenci::operator<=>(const Ogrenci& diger) const {
    return no_ <=> diger.no_;
}

std::ostream& operator<<(std::ostream& cikti, const Ogrenci& ogrenci) {
    return cikti << ogrenci.ad_ << ' ' << ogrenci.soyad_ << " (" << ogrenci.no_ << ')';
}

}
