#include "HashTablosu.hpp"

#include <functional>

namespace okul {

namespace {

std::size_t kovaSirasi(const std::string& no, std::size_t kapasite) {
    return std::hash<std::string>{}(no) % kapasite;
}

}

const Ogrenci* HashTablosu::bul(const std::string& no) const {
    if (!kovalar_.empty()) {
        for (const auto* ogrenci : kovalar_[kovaSirasi(no, kovalar_.size())]) {
            if (ogrenci->no() == no) {
                return ogrenci;
            }
        }
    }
    return nullptr;
}

bool HashTablosu::ekle(const Ogrenci* ogrenci) {
    if (!ogrenci || bul(ogrenci->no())) {
        return false;
    }
    if (kovalar_.empty()) {
        kovalar_.resize(8);
        boyut_ = 0;
    }
    if (boyut_ == kovalar_.size()) {
        std::vector<Kova> yeni(kovalar_.size() * 2);
        for (const auto& kova : kovalar_) {
            for (const auto* kayit : kova) {
                yeni[kovaSirasi(kayit->no(), yeni.size())].push_back(kayit);
            }
        }
        kovalar_.swap(yeni);
    }
    kovalar_[kovaSirasi(ogrenci->no(), kovalar_.size())].push_back(ogrenci);
    ++boyut_;
    return true;
}

}
