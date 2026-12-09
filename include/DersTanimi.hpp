#ifndef OKUL_DERSTANIMI_HPP
#define OKUL_DERSTANIMI_HPP

#include <string>

namespace okul {

struct DersTanimi {
    DersTanimi(const std::string& kod, const std::string& ad, int kredi);

    const std::string kod;
    const std::string ad;
    const int kredi;
};

}

#endif
