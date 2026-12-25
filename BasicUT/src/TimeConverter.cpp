#include "TimeConverter.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
namespace NTimeConverter {
double Convert(double in, ETimeConversionType ct) {
  if (!std::isfinite(in))
    throw std::invalid_argument("Input must be finite");
  if (in < 0)
    throw std::invalid_argument("Input must be non-negative");
  switch (ct) {
  case ETimeConversionType::SecondToMinute:

    return in / 60;
  case ETimeConversionType::MinuteToHour:

    return in / 60;
  case ETimeConversionType::HourToDay:

    return in / 24;
  case ETimeConversionType::DayToWeek:

    return in / 7;
  case ETimeConversionType::SecondToHour:

    return in / 3600;
  default:
    throw std::invalid_argument("Invalid conversion type");
  }
}
std::string FormatDuration(long long seconds) {
  if (seconds < 0)
    throw std::invalid_argument("Negative duration");
  std::ostringstream out;
  if (seconds >= 86400)
    out << seconds / 86400 << "d ";
  out << std::setfill('0') << std::setw(2) << seconds / 3600 % 24 << ':'
      << std::setw(2) << seconds / 60 % 60 << ':' << std::setw(2)
      << seconds % 60;
  return out.str();
}
} // namespace NTimeConverter
