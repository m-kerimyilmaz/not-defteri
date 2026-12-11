#ifndef OKUL_OBEK_HPP
#define OKUL_OBEK_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace okul {

template <typename T>
class Obek {
public:
    bool bosMu() const { return veriler_.empty(); }
    std::size_t boyut() const { return veriler_.size(); }

    const T& tepe() const {
        if (bosMu()) {
            throw std::out_of_range("Öbek boş.");
        }
        return veriler_.front();
    }

    void ekle(T deger) {
        veriler_.push_back(std::move(deger));
        auto i = boyut() - 1;
        while (i > 0) {
            const auto ust = (i - 1) / 2;
            if (!(veriler_[ust] < veriler_[i])) {
                break;
            }
            std::swap(veriler_[ust], veriler_[i]);
            i = ust;
        }
    }

    T cikar() {
        if (bosMu()) {
            throw std::out_of_range("Öbek boş.");
        }
        std::swap(veriler_.front(), veriler_.back());
        T sonuc = std::move(veriler_.back());
        veriler_.pop_back();
        std::size_t i = 0;
        while (i < boyut() / 2) {
            auto cocuk = 2 * i + 1;
            const auto sag = cocuk + 1;
            if (sag < boyut() && veriler_[cocuk] < veriler_[sag]) {
                cocuk = sag;
            }
            if (!(veriler_[i] < veriler_[cocuk])) {
                break;
            }
            std::swap(veriler_[i], veriler_[cocuk]);
            i = cocuk;
        }
        return sonuc;
    }

private:
    std::vector<T> veriler_;
};

}

#endif
