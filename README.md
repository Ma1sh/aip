# Алгоритмы и программирование · C++17

Три самостоятельных проекта по [материалам dd-thomas/aip](https://github.com/dd-thomas/aip). Общая часть и все пять вариантов каждой работы объединены в одной сборке проекта.

| Работа и отчёт | Что показать на зачёте |
|---|---|
| [01 · EnvironmentTest](EnvironmentTest/README.md) | Debug и Release, аргументы, библиотека Greeter, версия, слияние веток |
| [02 · BasicUT](BasicUT/README.md) | Четыре конвертера, формат времени, 76 тестов, пример провала |
| [03 · Benchmark](Benchmark/README.md) | Сортировки, контейнеры, поиск, [CSV](Benchmark/results/results.csv) и [график](Benchmark/results/graph.png) |

## Быстрый запуск

Нужны CMake 3.10+, компилятор C++17 и система сборки. В VS Code откройте папку одной работы и установите расширения C/C++ и CMake Tools. Команды ниже выполняются из корня репозитория для Linux или MinGW с одноконфигурационным генератором.

```sh
cmake -S EnvironmentTest -B EnvironmentTest/build -DCMAKE_BUILD_TYPE=Release -DENABLE_VERBOSE=ON
cmake --build EnvironmentTest/build --config Release
./EnvironmentTest/build/EnvironmentTest --name Egor

cmake -S BasicUT -B BasicUT/build -DCMAKE_BUILD_TYPE=Debug
cmake --build BasicUT/build --config Debug
./BasicUT/build/BasicUT --mode mass --in 2 --ct 4
./BasicUT/build/BasicUTRunner --filter Negative

cmake -S Benchmark -B Benchmark/build -DCMAKE_BUILD_TYPE=Release
cmake --build Benchmark/build --config Release
./Benchmark/build/Benchmark --algo std --size 10000 --repeats 3
./Benchmark/build/BenchmarkUTRunner --filter Edges --repeats 1
```

В PowerShell с генератором Visual Studio исполняемые файлы находятся в подкаталогах Debug или Release. Например, запустите `./BasicUT/build/Debug/BasicUTRunner.exe --filter Negative`. При первом запуске CMake генератор выбирается автоматически.

Полный Benchmark может занять несколько минут. Для демонстрации подходят фильтры Edges и V3_people_strings. В каждой папке есть собственный README с отчётом и командами. Историю первой работы можно посмотреть через `git log --graph --oneline --all`.
