#ifndef OKUL_NOTDEFTERIHATASI_HPP
#define OKUL_NOTDEFTERIHATASI_HPP

#include <stdexcept>

namespace okul {

class NotDefteriHatasi : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class GecersizNot : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

class AgirlikHatasi : public NotDefteriHatasi {
public:
    using NotDefteriHatasi::NotDefteriHatasi;
};

}

#endif
