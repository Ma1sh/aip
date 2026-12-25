#include "MassConverter.h"
#include <cmath>
#include <stdexcept>

namespace NMassConverter {
double Convert(double in, EMassConversionType ct) {
  if (!std::isfinite(in))
    throw std::invalid_argument("Input must be finite");
  if (in < 0)
    throw std::invalid_argument("Input must be non-negative");
  switch (ct) {
  case EMassConversionType::MilligramToGram:

    return in / 1000;
  case EMassConversionType::GramToKilogram:

    return in / 1000;
  case EMassConversionType::KilogramToTon:

    return in / 1000;
  case EMassConversionType::TonToKilogram:

    return in * 1000;
  case EMassConversionType::PoundToKilogram:

    return in * 0.45359237;
  default:
    throw std::invalid_argument("Invalid conversion type");
  }
}

} // namespace NMassConverter
