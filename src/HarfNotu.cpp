#include "HarfNotu.hpp"

#include <cmath>
#include <stdexcept>

namespace okul {
namespace {

struct NotAraligi {
    double altSinir;
    const char* harf;
    double katsayi;
};

constexpr NotAraligi notTablosu[] = {
    {90, "AA", 4.0}, {85, "BA", 3.5}, {80, "BB", 3.0},
    {75, "CB", 2.5}, {70, "CC", 2.0}, {65, "DC", 1.5},
    {60, "DD", 1.0}, {50, "FD", 0.5}, {0, "FF", 0.0}
};

}

double yuvarlanmisOrtalama(double ortalama) {
    if (!std::isfinite(ortalama)) {
        throw std::invalid_argument("Ortalama sonlu olmalı.");
    }
    return std::round(ortalama * 100) / 100;
}

std::string harfNotu(double ortalama) {
    const double yuvarlanmis = yuvarlanmisOrtalama(ortalama);
    for (const auto& aralik : notTablosu) {
        if (yuvarlanmis >= aralik.altSinir) {
            return aralik.harf;
        }
    }
    return "FF";
}

double harfKatsayisi(const std::string& harf) {
    for (const auto& aralik : notTablosu) {
        if (harf == aralik.harf) {
            return aralik.katsayi;
        }
    }
    throw std::invalid_argument("Bilinmeyen harf notu.");
}

}
