#include "Ogrenci.hpp"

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

}
