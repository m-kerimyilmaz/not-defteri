#include "DersTanimi.hpp"

#include <stdexcept>

namespace okul {

DersTanimi::DersTanimi(const std::string& kod, const std::string& ad, int kredi)
    : kod(kod), ad(ad), kredi(kredi) {
    if (kod.find_first_not_of(" \t\r\n\f\v") == std::string::npos ||
        ad.find_first_not_of(" \t\r\n\f\v") == std::string::npos) {
        throw std::invalid_argument("Ders kodu ve adı boş olamaz.");
    }
    if (kredi <= 0) {
        throw std::invalid_argument("Ders kredisi pozitif olmalı.");
    }
}

}
