#pragma once
#include <string>
namespace NTimeConverter {
enum class ETimeConversionType {
  SecondToMinute,
  MinuteToHour,
  HourToDay,
  DayToWeek,
  SecondToHour,
  UnsupportedConversion = 999
};
double Convert(double in, ETimeConversionType ct);
std::string FormatDuration(long long seconds);
} // namespace NTimeConverter
