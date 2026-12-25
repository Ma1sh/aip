#pragma once
#include <string>
namespace NTemperatureConverter {
enum class ETemperatureConversionType {
  CelsiusToFahrenheit,
  FahrenheitToCelsius,
  CelsiusToKelvin,
  KelvinToCelsius,
  FahrenheitToKelvin,
  UnsupportedConversion = 999
};
double Convert(double in, ETemperatureConversionType ct);

} // namespace NTemperatureConverter
