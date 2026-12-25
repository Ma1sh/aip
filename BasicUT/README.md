# Модульные тесты · варианты 1–5

[Коммит с решением 38b736d](https://github.com/Ma1sh/aip/commit/38b736d5ed6b55ffebecdf95c78555e0cb60c916) · [Условия](https://github.com/dd-thomas/aip)

## Запуск

```sh
cmake -S . -B build/Debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/Debug
cd build/Debug
./BasicUT --help
./BasicUTRunner
./BasicUTRunner --filter Negative
ctest -C Debug --output-on-failure
```

Исходная программа и два исходных теста


```text
-- The C compiler identification is GNU 14.2.0
-- The CXX compiler identification is GNU 14.2.0
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: /usr/bin/cc - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (0.6s)
-- Generating done (0.0s)
-- Build files have been written to: ~/aip/BasicUT/build
[ 16%] Building CXX object CMakeFiles/BasicUTRunner.dir/src/Converter.cpp.o
[ 33%] Building CXX object CMakeFiles/BasicUTRunner.dir/tests/testMain.cpp.o
[ 50%] Building CXX object CMakeFiles/BasicUT.dir/src/main.cpp.o
[ 66%] Building CXX object CMakeFiles/BasicUT.dir/src/Converter.cpp.o
[ 83%] Linking CXX executable BasicUT
[100%] Linking CXX executable BasicUTRunner
[100%] Built target BasicUT
[100%] Built target BasicUTRunner
123 CentimeterToMeter equals 1.23
Running 2 tests...
[PASS] Test 1
[PASS] Test 2
Results: 2 passed, 0 failed
```

## 1–4. Преобразования

В каждом режиме нумерация начинается с нуля. Порядок соответствует значениям --ct слева направо.

| Режим | Преобразования |
|---|---|
| length | мм→м, см→м, дм→м, м→км, м→мм, м→см, м→дм, км→м |
| mass | мг→г, г→кг, кг→т, т→кг, фунт→кг |
| temperature | °C→°F, °F→°C, °C→K, K→°C, °F→K |
| time | с→мин, мин→ч, ч→сут, сут→нед, с→ч |
| duration | целые секунды → дни и часы с минутами и секундами, без --ct |

Ноль допустим. Температура ограничена абсолютным нулём в исходной шкале. При нарушении границы выбрасывается out_of_range. Все четыре модуля отклоняют NaN и бесконечности через invalid_argument. Обратные преобразования длины проверены на 0, 1, 0.001 и 123456.789.


```text
./BasicUT --in 250 --ct 1
length [1] 250 -> 2.5
./BasicUT --mode mass --in 2 --ct 4
mass [4] 2 -> 0.90718474
./BasicUT --mode temperature --in -40 --ct 0
temperature [0] -40 -> -40
./BasicUT --mode duration --in 90061
1d 01:01:01
./BasicUT --mode time --in 3600 --ct 4
time [4] 3600 -> 1
./BasicUT --in 1.5 --ct 4
length [4] 1.5 -> 1500
[PASS] NegativeInput 73.048 us
[PASS] MassNegativeInput 6.46 us
[PASS] TimeNegativeInput 4.507 us
[PASS] NegativeDuration 4.036 us
[PASS] NegativeMessage 2.494 us
[PASS] NegativeForty 8.242 us
6 passed, 0 failed, 136.983 us total
```

## 5. Проверка раннера

Коэффициент 0.45359237 временно заменён на 0.45. Тест для нуля не выявил подмену, поэтому важен и положительный пример.


```text
[FAIL] Expected 0.453592, got 0.450000 PoundToKilogram 150.272 us
[PASS] PoundToKilogramZero 1.712 us
1 passed, 1 failed, 185.123 us total
exit=1
```

После исправления коэффициента


```text
[PASS] MillimeterToMeter 2137 us
[PASS] MillimeterToMeterZero 2.944 us
[PASS] CentimeterToMeter 1.142 us
[PASS] CentimeterToMeterZero 0.911 us
[PASS] DecimeterToMeter 0.841 us
[PASS] DecimeterToMeterZero 0.741 us
[PASS] MeterToKilometer 0.781 us
[PASS] MeterToKilometerZero 0.751 us
[PASS] MeterToMillimeter 1.813 us
[PASS] MeterToMillimeterZero 0.922 us
[PASS] MeterToCentimeter 1.232 us
[PASS] MeterToCentimeterZero 0.901 us
[PASS] MeterToDecimeter 6.46 us
[PASS] MeterToDecimeterZero 1.202 us
[PASS] KilometerToMeter 1.472 us
[PASS] KilometerToMeterZero 0.821 us
[PASS] UnsupportedConversionType 136.692 us
[PASS] NegativeInput 6.27 us
[PASS] MilligramToGram 1.112 us
[PASS] MilligramToGramZero 0.981 us
[PASS] GramToKilogram 0.791 us
[PASS] GramToKilogramZero 1.041 us
[PASS] KilogramToTon 0.721 us
[PASS] KilogramToTonZero 0.731 us
[PASS] TonToKilogram 1.322 us
[PASS] TonToKilogramZero 0.731 us
[PASS] PoundToKilogram 1.322 us
[PASS] PoundToKilogramZero 0.831 us
[PASS] MassUnsupportedConversionType 6.149 us
[PASS] MassNegativeInput 5.969 us
[PASS] CelsiusToFahrenheit 1.593 us
[PASS] CelsiusToFahrenheitBoundary 7.912 us
[PASS] FahrenheitToCelsius 1.001 us
[PASS] FahrenheitToCelsiusBoundary 6.639 us
[PASS] CelsiusToKelvin 1.212 us
[PASS] CelsiusToKelvinBoundary 5.998 us
[PASS] KelvinToCelsius 0.841 us
[PASS] KelvinToCelsiusBoundary 6.219 us
[PASS] FahrenheitToKelvin 1.152 us
[PASS] FahrenheitToKelvinBoundary 5.388 us
[PASS] TemperatureUnsupportedConversionType 5.518 us
[PASS] SecondToMinute 1.101 us
[PASS] SecondToMinuteZero 0.771 us
[PASS] MinuteToHour 0.901 us
[PASS] MinuteToHourZero 3104.59 us
[PASS] HourToDay 2.464 us
[PASS] HourToDayZero 0.631 us
[PASS] DayToWeek 0.661 us
[PASS] DayToWeekZero 0.501 us
[PASS] SecondToHour 0.491 us
[PASS] SecondToHourZero 0.521 us
[PASS] TimeUnsupportedConversionType 24.146 us
[PASS] TimeNegativeInput 4.357 us
[PASS] Format0 97.674 us
[PASS] Format59 0.842 us
[PASS] Format60 0.641 us
[PASS] Format3599 0.51 us
[PASS] Format3600 0.571 us
[PASS] Format86399 0.481 us
[PASS] Format86400 0.671 us
[PASS] Format90061 0.691 us
[PASS] Format93784 0.641 us
[PASS] NegativeDuration 5.228 us
[PASS] RoundTrip0 23.344 us
[PASS] RoundTrip1 2.084 us
[PASS] RoundTrip2 2.103 us
[PASS] RoundTrip3 1.832 us
[PASS] NegativeMessage 3.174 us
[PASS] NonFinite 5.728 us
[PASS] Boiling 1.071 us
[PASS] NegativeForty 0.691 us
[PASS] TemperatureRoundTrip 2.244 us
[PASS] FixtureTrue 8.202 us
[PASS] FixtureEqual 4.897 us
[PASS] FixtureThrows 6.45 us
[PASS] FixtureWrongType 12.488 us
76 passed, 0 failed, 6989.69 us total
Test project ~/aip/BasicUT/build/Debug
    Start 1: BasicUTRunner
1/1 Test #1: BasicUTRunner ....................   Passed    0.01 sec

100% tests passed out of 1

Total Test time (real) =   0.01 sec
```

## Ответы на контрольные вопросы

1. Функции Converter независимы от ввода и печати. Тест вызывает функцию напрямую и проверяет возвращаемое значение или исключение.
2. В исходном проекте обе цели компилировали Converter.cpp. Теперь CMake собирает статическую библиотеку Converters один раз и связывает с ней обе программы.
3. Десятичные дроби часто округляются в двоичном представлении. Для этих примеров AssertEqual проверяет абсолютную погрешность до 10⁻⁹.
4. Код 1 позволяет CTest и скрипту сборки обнаружить провал без анализа текста. При успешном выполнении код равен 0.
5. Модульный тест автоматически сопоставляет результат конкретной функции с ожиданием. Ручной запуск дополнительно проверяет ввод и вывод, а оценку оставляет человеку.
