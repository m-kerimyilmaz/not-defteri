#ifndef OKUL_ALGORITMALAR_HPP
#define OKUL_ALGORITMALAR_HPP

#include <cstddef>
#include <utility>
#include <vector>

namespace okul {

template <typename T, typename Karsilastir>
void sirala(std::vector<T>& liste, Karsilastir onceGelir) {
    for (std::size_t i = 1; i < liste.size(); ++i) {
        T deger = std::move(liste[i]);
        std::size_t yer = i;
        while (yer > 0 && onceGelir(deger, liste[yer - 1])) {
            liste[yer] = std::move(liste[yer - 1]);
            --yer;
        }
        liste[yer] = std::move(deger);
    }
}

template <typename T, typename Kosul>
std::vector<T> filtrele(const std::vector<T>& liste, Kosul kosul) {
    std::vector<T> sonuc;
    for (const auto& deger : liste) {
        if (kosul(deger)) {
            sonuc.push_back(deger);
        }
    }
    return sonuc;
}

}

#endif
