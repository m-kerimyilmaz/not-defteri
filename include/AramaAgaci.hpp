#ifndef OKUL_ARAMAAGACI_HPP
#define OKUL_ARAMAAGACI_HPP

#include <memory>
#include <utility>

namespace okul {

template <typename T>
class AramaAgaci {
    struct Dugum {
        explicit Dugum(T veri) : deger(std::move(veri)) {}
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;
    };

public:
    void ekle(T deger) {
        auto* bag = &kok_;
        while (*bag) {
            if (deger < (*bag)->deger) {
                bag = &(*bag)->sol;
            } else {
                bag = &(*bag)->sag;
            }
        }
        *bag = std::make_unique<Dugum>(std::move(deger));
    }

    template <typename Islem>
    void icSira(Islem islem) const {
        gez(kok_.get(), islem);
    }

private:
    template <typename Islem>
    static void gez(const Dugum* dugum, Islem& islem) {
        if (dugum) {
            gez(dugum->sol.get(), islem);
            islem(dugum->deger);
            gez(dugum->sag.get(), islem);
        }
    }

    std::unique_ptr<Dugum> kok_;
};

}

#endif
