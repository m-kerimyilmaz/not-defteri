#include "Ogrenci.hpp"

#include <ostream>

namespace okul {

Ogrenci::Ogrenci(const std::string& no, const std::string& ad, const std::string& soyad)
    : no_(no), ad_(ad), soyad_(soyad) {}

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
    if (no_.size() != 9 || ad_.empty()) {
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
