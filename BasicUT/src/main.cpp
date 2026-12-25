#include "Converter.h"
#include "MassConverter.h"
#include "TemperatureConverter.h"
#include "TimeConverter.h"
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
using namespace std;
int main(int argc, char **argv) try {
  if (argc == 1 || (argc == 2 && string(argv[1]) == "--help")) {
    cout
        << "BasicUT [--mode length|mass|temperature|time] --in NUMBER --ct ID\n"
        << "length: 0=MillimeterToMeter 1=CentimeterToMeter 2=DecimeterToMeter "
           "3=MeterToKilometer 4=MeterToMillimeter 5=MeterToCentimeter "
           "6=MeterToDecimeter 7=KilometerToMeter\n"
        << "mass: 0=MilligramToGram 1=GramToKilogram 2=KilogramToTon "
           "3=TonToKilogram 4=PoundToKilogram\n"
        << "temperature: 0=CelsiusToFahrenheit 1=FahrenheitToCelsius "
           "2=CelsiusToKelvin 3=KelvinToCelsius 4=FahrenheitToKelvin\n"
        << "time: 0=SecondToMinute 1=MinuteToHour 2=HourToDay 3=DayToWeek "
           "4=SecondToHour\n"
        << "BasicUT --mode duration --in SECONDS\n";
    return argc == 1 ? 1 : 0;
  }
  map<string, string> args;
  for (int i = 1; i < argc; i += 2) {
    string k = argv[i];
    if (i + 1 >= argc || args.count(k) ||
        (k != "--in" && k != "--ct" && k != "--mode"))
      throw invalid_argument(k);
    args[k] = argv[i + 1];
  }
  auto mode = args.count("--mode") ? args.at("--mode") : "length";
  auto value = args.at("--in");
  size_t pos;
  if (mode == "duration") {
    auto seconds = stoll(value, &pos);
    if (pos != value.size() || args.count("--ct"))
      throw invalid_argument("duration");
    cout << NTimeConverter::FormatDuration(seconds) << endl;
    return 0;
  }
  auto x = stod(value, &pos);
  if (pos != value.size())
    throw invalid_argument("input");
  int id = stoi(args.at("--ct"), &pos);
  if (pos != args.at("--ct").size())
    throw invalid_argument("type");
  double y;
  if (mode == "length")
    y = NConverter::Convert(x, static_cast<NConverter::EConversionType>(id));
  else if (mode == "mass")
    y = NMassConverter::Convert(
        x, static_cast<NMassConverter::EMassConversionType>(id));
  else if (mode == "temperature")
    y = NTemperatureConverter::Convert(
        x, static_cast<NTemperatureConverter::ETemperatureConversionType>(id));
  else if (mode == "time")
    y = NTimeConverter::Convert(
        x, static_cast<NTimeConverter::ETimeConversionType>(id));
  else
    throw invalid_argument("mode");
  cout << setprecision(12) << mode << " [" << id << "] " << x << " -> " << y
       << endl;
} catch (const exception &e) {
  cerr << "Error: " << e.what() << ". See --help\n";
  return 1;
}
