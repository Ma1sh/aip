#include "TemperatureConverter.h"
#include <cmath>
#include <stdexcept>

namespace NTemperatureConverter {
double Convert(double in, ETemperatureConversionType ct) {
  if (!std::isfinite(in))
    throw std::invalid_argument("Input must be finite");

  switch (ct) {
  case ETemperatureConversionType::CelsiusToFahrenheit:
    if (in < -273.15)
      throw std::out_of_range("Below absolute zero");
    return in * 1.8 + 32;
  case ETemperatureConversionType::FahrenheitToCelsius:
    if (in < -459.67)
      throw std::out_of_range("Below absolute zero");
    return (in - 32) / 1.8;
  case ETemperatureConversionType::CelsiusToKelvin:
    if (in < -273.15)
      throw std::out_of_range("Below absolute zero");
    return in + 273.15;
  case ETemperatureConversionType::KelvinToCelsius:
    if (in < 0)
      throw std::out_of_range("Below absolute zero");
    return in - 273.15;
  case ETemperatureConversionType::FahrenheitToKelvin:
    if (in < -459.67)
      throw std::out_of_range("Below absolute zero");
    return (in + 459.67) / 1.8;
  default:
    throw std::invalid_argument("Invalid conversion type");
  }
}

} // namespace NTemperatureConverter
