#ifndef OKUL_LISTE_HPP
#define OKUL_LISTE_HPP

#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

namespace okul {

template <typename T>
struct Dugum {
    explicit Dugum(T deger) : deger(std::move(deger)) {}

    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

template <typename T>
class ListeYineleyici {
    using DugumTipi = Dugum<std::remove_const_t<T>>;
    using Isaretci = std::conditional_t<std::is_const_v<T>, const DugumTipi*, DugumTipi*>;

public:
    explicit ListeYineleyici(Isaretci dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator==(const ListeYineleyici& diger) const = default;
    bool operator!=(const ListeYineleyici& diger) const { return dugum_ != diger.dugum_; }

private:
    Isaretci dugum_;
};

template <typename T>
class Liste {
public:
    Liste() = default;
    Liste(Liste&& diger) noexcept { sonaTasi(std::move(diger)); }
    Liste& operator=(Liste&& diger) noexcept {
        if (this != &diger) {
            temizle();
            sonaTasi(std::move(diger));
        }
        return *this;
    }
    ~Liste() { temizle(); }

    void ekleSona(T deger) {
        auto yeni = std::make_unique<Dugum<T>>(std::move(deger));
        auto* adres = yeni.get();
        if (son_) {
            son_->sonraki = std::move(yeni);
        } else {
            ilk_ = std::move(yeni);
        }
        son_ = adres;
        ++boyut_;
    }

    // Hazır düğümleri yeniden bellek ayırmadan listenin sonuna bağlar.
    void sonaTasi(Liste&& diger) noexcept {
        if (this == &diger || diger.bosMu()) {
            return;
        }
        if (son_) {
            son_->sonraki = std::move(diger.ilk_);
        } else {
            ilk_ = std::move(diger.ilk_);
        }
        son_ = std::exchange(diger.son_, nullptr);
        boyut_ += std::exchange(diger.boyut_, 0);
    }

    bool bosMu() const { return boyut_ == 0; }
    std::size_t boyut() const { return boyut_; }
    ListeYineleyici<T> begin() { return ListeYineleyici<T>(ilk_.get()); }
    ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }
    ListeYineleyici<const T> begin() const { return ListeYineleyici<const T>(ilk_.get()); }
    ListeYineleyici<const T> end() const { return ListeYineleyici<const T>(nullptr); }

private:
    void temizle() {
        while (ilk_) {
            auto sonraki = std::move(ilk_->sonraki);
            ilk_ = std::move(sonraki);
        }
        son_ = nullptr;
        boyut_ = 0;
    }

    std::unique_ptr<Dugum<T>> ilk_;
    Dugum<T>* son_ = nullptr;
    std::size_t boyut_ = 0;
};

}

#endif
