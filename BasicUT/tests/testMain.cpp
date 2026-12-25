#include "Converter.h"
#include "Fixture.h"
#include "MassConverter.h"
#include "TemperatureConverter.h"
#include "TimeConverter.h"
#include <cmath>
#include <limits>
using namespace std;
using L = NConverter::EConversionType;
using T = NTemperatureConverter::ETemperatureConversionType;
int main(int argc, char **argv) {
  if (argc != 1 && (argc != 3 || string(argv[1]) != "--filter"))
    return 1;
  CFixture f;
  f.AddTest("MillimeterToMeter", [] {
    AssertEqual(1, NConverter::Convert(
                       1000, NConverter::EConversionType::MillimeterToMeter));
  });
  f.AddTest("MillimeterToMeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::MillimeterToMeter));
  });
  f.AddTest("CentimeterToMeter", [] {
    AssertEqual(1, NConverter::Convert(
                       100, NConverter::EConversionType::CentimeterToMeter));
  });
  f.AddTest("CentimeterToMeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::CentimeterToMeter));
  });
  f.AddTest("DecimeterToMeter", [] {
    AssertEqual(1, NConverter::Convert(
                       10, NConverter::EConversionType::DecimeterToMeter));
  });
  f.AddTest("DecimeterToMeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::DecimeterToMeter));
  });
  f.AddTest("MeterToKilometer", [] {
    AssertEqual(1, NConverter::Convert(
                       1000, NConverter::EConversionType::MeterToKilometer));
  });
  f.AddTest("MeterToKilometerZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::MeterToKilometer));
  });
  f.AddTest("MeterToMillimeter", [] {
    AssertEqual(1000, NConverter::Convert(
                          1, NConverter::EConversionType::MeterToMillimeter));
  });
  f.AddTest("MeterToMillimeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::MeterToMillimeter));
  });
  f.AddTest("MeterToCentimeter", [] {
    AssertEqual(100, NConverter::Convert(
                         1, NConverter::EConversionType::MeterToCentimeter));
  });
  f.AddTest("MeterToCentimeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::MeterToCentimeter));
  });
  f.AddTest("MeterToDecimeter", [] {
    AssertEqual(10, NConverter::Convert(
                        1, NConverter::EConversionType::MeterToDecimeter));
  });
  f.AddTest("MeterToDecimeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::MeterToDecimeter));
  });
  f.AddTest("KilometerToMeter", [] {
    AssertEqual(1000, NConverter::Convert(
                          1, NConverter::EConversionType::KilometerToMeter));
  });
  f.AddTest("KilometerToMeterZero", [] {
    AssertEqual(0, NConverter::Convert(
                       0, NConverter::EConversionType::KilometerToMeter));
  });
  f.AddTest("UnsupportedConversionType", [] {
    AssertThrows<invalid_argument>([] {
      NConverter::Convert(12,
                          NConverter::EConversionType::UnsupportedConversion);
    });
  });
  f.AddTest("NegativeInput", [] {
    AssertThrows<invalid_argument>([] {
      NConverter::Convert(-1, NConverter::EConversionType::MillimeterToMeter);
    });
  });
  f.AddTest("MilligramToGram", [] {
    AssertEqual(
        1, NMassConverter::Convert(
               1000, NMassConverter::EMassConversionType::MilligramToGram));
  });
  f.AddTest("MilligramToGramZero", [] {
    AssertEqual(0,
                NMassConverter::Convert(
                    0, NMassConverter::EMassConversionType::MilligramToGram));
  });
  f.AddTest("GramToKilogram", [] {
    AssertEqual(1,
                NMassConverter::Convert(
                    1000, NMassConverter::EMassConversionType::GramToKilogram));
  });
  f.AddTest("GramToKilogramZero", [] {
    AssertEqual(0, NMassConverter::Convert(
                       0, NMassConverter::EMassConversionType::GramToKilogram));
  });
  f.AddTest("KilogramToTon", [] {
    AssertEqual(1,
                NMassConverter::Convert(
                    1000, NMassConverter::EMassConversionType::KilogramToTon));
  });
  f.AddTest("KilogramToTonZero", [] {
    AssertEqual(0, NMassConverter::Convert(
                       0, NMassConverter::EMassConversionType::KilogramToTon));
  });
  f.AddTest("TonToKilogram", [] {
    AssertEqual(1000,
                NMassConverter::Convert(
                    1, NMassConverter::EMassConversionType::TonToKilogram));
  });
  f.AddTest("TonToKilogramZero", [] {
    AssertEqual(0, NMassConverter::Convert(
                       0, NMassConverter::EMassConversionType::TonToKilogram));
  });
  f.AddTest("PoundToKilogram", [] {
    AssertEqual(0.45359237,
                NMassConverter::Convert(
                    1, NMassConverter::EMassConversionType::PoundToKilogram));
  });
  f.AddTest("PoundToKilogramZero", [] {
    AssertEqual(0,
                NMassConverter::Convert(
                    0, NMassConverter::EMassConversionType::PoundToKilogram));
  });
  f.AddTest("MassUnsupportedConversionType", [] {
    AssertThrows<invalid_argument>([] {
      NMassConverter::Convert(
          12, NMassConverter::EMassConversionType::UnsupportedConversion);
    });
  });
  f.AddTest("MassNegativeInput", [] {
    AssertThrows<invalid_argument>([] {
      NMassConverter::Convert(
          -1, NMassConverter::EMassConversionType::MilligramToGram);
    });
  });
  f.AddTest("CelsiusToFahrenheit", [] {
    AssertEqual(32, NTemperatureConverter::Convert(
                        0, NTemperatureConverter::ETemperatureConversionType::
                               CelsiusToFahrenheit));
  });
  f.AddTest("CelsiusToFahrenheitBoundary", [] {
    AssertEqual(-459.67,
                NTemperatureConverter::Convert(
                    -273.15, NTemperatureConverter::ETemperatureConversionType::
                                 CelsiusToFahrenheit));
    AssertThrows<out_of_range>([] {
      NTemperatureConverter::Convert(
          -273.15 - 0.001, NTemperatureConverter::ETemperatureConversionType::
                               CelsiusToFahrenheit);
    });
  });
  f.AddTest("FahrenheitToCelsius", [] {
    AssertEqual(0, NTemperatureConverter::Convert(
                       32, NTemperatureConverter::ETemperatureConversionType::
                               FahrenheitToCelsius));
  });
  f.AddTest("FahrenheitToCelsiusBoundary", [] {
    AssertEqual(-273.15,
                NTemperatureConverter::Convert(
                    -459.67, NTemperatureConverter::ETemperatureConversionType::
                                 FahrenheitToCelsius));
    AssertThrows<out_of_range>([] {
      NTemperatureConverter::Convert(
          -459.67 - 0.001, NTemperatureConverter::ETemperatureConversionType::
                               FahrenheitToCelsius);
    });
  });
  f.AddTest("CelsiusToKelvin", [] {
    AssertEqual(273.15,
                NTemperatureConverter::Convert(
                    0, NTemperatureConverter::ETemperatureConversionType::
                           CelsiusToKelvin));
  });
  f.AddTest("CelsiusToKelvinBoundary", [] {
    AssertEqual(0,
                NTemperatureConverter::Convert(
                    -273.15, NTemperatureConverter::ETemperatureConversionType::
                                 CelsiusToKelvin));
    AssertThrows<out_of_range>([] {
      NTemperatureConverter::Convert(
          -273.15 - 0.001,
          NTemperatureConverter::ETemperatureConversionType::CelsiusToKelvin);
    });
  });
  f.AddTest("KelvinToCelsius", [] {
    AssertEqual(0,
                NTemperatureConverter::Convert(
                    273.15, NTemperatureConverter::ETemperatureConversionType::
                                KelvinToCelsius));
  });
  f.AddTest("KelvinToCelsiusBoundary", [] {
    AssertEqual(-273.15,
                NTemperatureConverter::Convert(
                    0, NTemperatureConverter::ETemperatureConversionType::
                           KelvinToCelsius));
    AssertThrows<out_of_range>([] {
      NTemperatureConverter::Convert(
          0 - 0.001,
          NTemperatureConverter::ETemperatureConversionType::KelvinToCelsius);
    });
  });
  f.AddTest("FahrenheitToKelvin", [] {
    AssertEqual(273.15,
                NTemperatureConverter::Convert(
                    32, NTemperatureConverter::ETemperatureConversionType::
                            FahrenheitToKelvin));
  });
  f.AddTest("FahrenheitToKelvinBoundary", [] {
    AssertEqual(0,
                NTemperatureConverter::Convert(
                    -459.67, NTemperatureConverter::ETemperatureConversionType::
                                 FahrenheitToKelvin));
    AssertThrows<out_of_range>([] {
      NTemperatureConverter::Convert(
          -459.67 - 0.001, NTemperatureConverter::ETemperatureConversionType::
                               FahrenheitToKelvin);
    });
  });
  f.AddTest("TemperatureUnsupportedConversionType", [] {
    AssertThrows<invalid_argument>([] {
      NTemperatureConverter::Convert(
          12, NTemperatureConverter::ETemperatureConversionType::
                  UnsupportedConversion);
    });
  });
  f.AddTest("SecondToMinute", [] {
    AssertEqual(1,
                NTimeConverter::Convert(
                    60, NTimeConverter::ETimeConversionType::SecondToMinute));
  });
  f.AddTest("SecondToMinuteZero", [] {
    AssertEqual(0, NTimeConverter::Convert(
                       0, NTimeConverter::ETimeConversionType::SecondToMinute));
  });
  f.AddTest("MinuteToHour", [] {
    AssertEqual(1, NTimeConverter::Convert(
                       60, NTimeConverter::ETimeConversionType::MinuteToHour));
  });
  f.AddTest("MinuteToHourZero", [] {
    AssertEqual(0, NTimeConverter::Convert(
                       0, NTimeConverter::ETimeConversionType::MinuteToHour));
  });
  f.AddTest("HourToDay", [] {
    AssertEqual(1, NTimeConverter::Convert(
                       24, NTimeConverter::ETimeConversionType::HourToDay));
  });
  f.AddTest("HourToDayZero", [] {
    AssertEqual(0, NTimeConverter::Convert(
                       0, NTimeConverter::ETimeConversionType::HourToDay));
  });
  f.AddTest("DayToWeek", [] {
    AssertEqual(1, NTimeConverter::Convert(
                       7, NTimeConverter::ETimeConversionType::DayToWeek));
  });
  f.AddTest("DayToWeekZero", [] {
    AssertEqual(0, NTimeConverter::Convert(
                       0, NTimeConverter::ETimeConversionType::DayToWeek));
  });
  f.AddTest("SecondToHour", [] {
    AssertEqual(1,
                NTimeConverter::Convert(
                    3600, NTimeConverter::ETimeConversionType::SecondToHour));
  });
  f.AddTest("SecondToHourZero", [] {
    AssertEqual(0, NTimeConverter::Convert(
                       0, NTimeConverter::ETimeConversionType::SecondToHour));
  });
  f.AddTest("TimeUnsupportedConversionType", [] {
    AssertThrows<invalid_argument>([] {
      NTimeConverter::Convert(
          12, NTimeConverter::ETimeConversionType::UnsupportedConversion);
    });
  });
  f.AddTest("TimeNegativeInput", [] {
    AssertThrows<invalid_argument>([] {
      NTimeConverter::Convert(
          -1, NTimeConverter::ETimeConversionType::SecondToMinute);
    });
  });
  f.AddTest("Format0", [] {
    AssertTrue(NTimeConverter::FormatDuration(0) == "00:00:00", "duration");
  });
  f.AddTest("Format59", [] {
    AssertTrue(NTimeConverter::FormatDuration(59) == "00:00:59", "duration");
  });
  f.AddTest("Format60", [] {
    AssertTrue(NTimeConverter::FormatDuration(60) == "00:01:00", "duration");
  });
  f.AddTest("Format3599", [] {
    AssertTrue(NTimeConverter::FormatDuration(3599) == "00:59:59", "duration");
  });
  f.AddTest("Format3600", [] {
    AssertTrue(NTimeConverter::FormatDuration(3600) == "01:00:00", "duration");
  });
  f.AddTest("Format86399", [] {
    AssertTrue(NTimeConverter::FormatDuration(86399) == "23:59:59", "duration");
  });
  f.AddTest("Format86400", [] {
    AssertTrue(NTimeConverter::FormatDuration(86400) == "1d 00:00:00",
               "duration");
  });
  f.AddTest("Format90061", [] {
    AssertTrue(NTimeConverter::FormatDuration(90061) == "1d 01:01:01",
               "duration");
  });
  f.AddTest("Format93784", [] {
    AssertTrue(NTimeConverter::FormatDuration(93784) == "1d 02:03:04",
               "duration");
  });
  f.AddTest("NegativeDuration", [] {
    AssertThrows<invalid_argument>([] { NTimeConverter::FormatDuration(-1); });
  });
  f.AddTest("RoundTrip0", [] {
    for (double x : {0., 1., 0.001, 123456.789})
      AssertEqual(
          x, Convert(Convert(x, L::MillimeterToMeter), L::MeterToMillimeter));
  });
  f.AddTest("RoundTrip1", [] {
    for (double x : {0., 1., 0.001, 123456.789})
      AssertEqual(
          x, Convert(Convert(x, L::CentimeterToMeter), L::MeterToCentimeter));
  });
  f.AddTest("RoundTrip2", [] {
    for (double x : {0., 1., 0.001, 123456.789})
      AssertEqual(
          x, Convert(Convert(x, L::DecimeterToMeter), L::MeterToDecimeter));
  });
  f.AddTest("RoundTrip3", [] {
    for (double x : {0., 1., 0.001, 123456.789})
      AssertEqual(
          x, Convert(Convert(x, L::MeterToKilometer), L::KilometerToMeter));
  });
  f.AddTest("NegativeMessage", [] {
    try {
      Convert(-1, L::MeterToKilometer);
    } catch (const invalid_argument &e) {
      AssertTrue(string(e.what()) == "Input must be non-negative",
                 "error text");
      return;
    }
    throw runtime_error("missing exception");
  });
  f.AddTest("NonFinite", [] {
    for (double x : {std::nan(""), numeric_limits<double>::infinity()})
      AssertThrows<invalid_argument>([x] { Convert(x, L::MeterToKilometer); });
  });
  f.AddTest("Boiling",
            [] { AssertEqual(212, Convert(100, T::CelsiusToFahrenheit)); });
  f.AddTest("NegativeForty",
            [] { AssertEqual(-40, Convert(-40, T::CelsiusToFahrenheit)); });
  f.AddTest("TemperatureRoundTrip", [] {
    for (double x : {-40., 0., 25.6, 100.})
      AssertEqual(x, Convert(Convert(x, T::CelsiusToFahrenheit),
                             T::FahrenheitToCelsius));
  });
  f.AddTest("FixtureTrue", [] {
    AssertThrows<runtime_error>([] { AssertTrue(false, "false"); });
  });
  f.AddTest("FixtureEqual", [] {
    AssertThrows<runtime_error>([] { AssertEqual(1, 2, 0.01); });
  });
  f.AddTest("FixtureThrows", [] {
    AssertThrows<runtime_error>([] { AssertThrows<invalid_argument>([] {}); });
  });
  f.AddTest("FixtureWrongType", [] {
    AssertThrows<runtime_error>([] {
      AssertThrows<invalid_argument>([] { throw out_of_range("x"); });
    });
  });
  return f.Run(argc == 3 ? argv[2] : "");
}
