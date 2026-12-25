#include "Converter.h"
#include <cmath>
#include <stdexcept>

namespace NConverter {
double Convert(double in, EConversionType ct) {
  if (!std::isfinite(in))
    throw std::invalid_argument("Input must be finite");
  if (in < 0)
    throw std::invalid_argument("Input must be non-negative");
  switch (ct) {
  case EConversionType::MillimeterToMeter:

    return in / 1000;
  case EConversionType::CentimeterToMeter:

    return in / 100;
  case EConversionType::DecimeterToMeter:

    return in / 10;
  case EConversionType::MeterToKilometer:

    return in / 1000;
  case EConversionType::MeterToMillimeter:

    return in * 1000;
  case EConversionType::MeterToCentimeter:

    return in * 100;
  case EConversionType::MeterToDecimeter:

    return in * 10;
  case EConversionType::KilometerToMeter:

    return in * 1000;
  default:
    throw std::invalid_argument("Invalid conversion type");
  }
}

} // namespace NConverter
