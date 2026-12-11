#ifndef OKUL_NOTDEFTERI_HPP
#define OKUL_NOTDEFTERI_HPP

#include "Karne.hpp"
#include "HashTablosu.hpp"
#include "Liste.hpp"
#include "Ogrenci.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace okul {

struct DersRaporu {
    std::string kod;
    std::string ad;
    std::size_t kayitli = 0;
    std::size_t tamamlanan = 0;
    double sinifOrtalamasi = 0;
    double enYuksek = 0;
    double enDusuk = 0;
};

class NotDefteri {
public:
    void ogrenciEkle(Ogrenci ogrenci);
    const Ogrenci* ogrenciBul(const std::string& no) const;
    const Liste<Ogrenci>& ogrenciler() const;

    void dersTanimla(const std::string& kod, const std::string& ad, int kredi);
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const;

    void derseKaydet(const std::string& no, const std::string& kod);
    // Öğrenci veya ders kaydı eklendikten sonra ilgili referansı yeniden alın.
    const Karne& karne(const std::string& no) const;
    const DersKaydi& dersKaydi(const std::string& no, const std::string& kod) const;
    void degerlendirmeEkle(const std::string& no, const std::string& kod,
                           std::unique_ptr<Degerlendirme> degerlendirme);
    DersRaporu dersRaporu(const std::string& kod) const;
    std::vector<std::pair<double, std::string>> onurListesi(std::size_t adet) const;
    std::vector<const Ogrenci*> alfabetikOgrenciler() const;
    bool ornekVeriEkle();

private:
    std::size_t karneSirasi(const std::string& no) const;

    Liste<Ogrenci> ogrenciler_;
    HashTablosu ogrenciIndeksi_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<Karne> karneler_;
    bool ornekYuklendi_ = false;
};

}

#endif
