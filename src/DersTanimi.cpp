#include "DersTanimi.hpp"

#include <stdexcept>

namespace okul {

DersTanimi::DersTanimi(const std::string& kod, const std::string& ad, int kredi)
    : kod(kod), ad(ad), kredi(kredi) {
    if (kod.empty() || ad.empty()) {
        throw std::invalid_argument("Ders kodu ve adı boş olamaz.");
    }
    if (kredi <= 0) {
        throw std::invalid_argument("Ders kredisi pozitif olmalı.");
    }
}

}
