#ifndef OKUL_DERSKAYDI_HPP
#define OKUL_DERSKAYDI_HPP

#include "Degerlendirme.hpp"
#include "DersTanimi.hpp"

#include <cstddef>
#include <memory>
#include <vector>

namespace okul {

class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);
    DersKaydi(DersKaydi&&) noexcept = default;
    DersKaydi& operator=(DersKaydi&&) noexcept = default;

    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> degerlendirme);
    const DersTanimi& ders() const;
    std::size_t degerlendirmeSayisi() const;
    const Degerlendirme& degerlendirme(std::size_t sira) const;
    double ortalama() const;
    double toplamAgirlik() const;
    double kalanAgirlik() const;
    void ekAgirligiKontrolEt(double agirlik) const;
    bool agirliklarTamMi() const;

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> degerlendirmeler_;
};

}

#endif
