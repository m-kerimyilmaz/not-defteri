#ifndef OKUL_HARFNOTU_HPP
#define OKUL_HARFNOTU_HPP

#include <string>

namespace okul {

double yuvarlanmisOrtalama(double ortalama);
std::string harfNotu(double ortalama);
double harfKatsayisi(const std::string& harf);

}

#endif
