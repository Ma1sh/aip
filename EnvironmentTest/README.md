# Настройка окружения · варианты 1–5

[Коммит с решением e916715](https://github.com/Ma1sh/aip/commit/e916715ac883f2b01b12e7d0077da7c47e006f1b) · [Условия](https://github.com/dd-thomas/aip)

## Сборка из терминала

Проверка выполнена на Debian 13, GCC 14.2, CMake 4.5.1, Git 2.56.1. В VS Code следует открыть папку EnvironmentTest и выбрать CMake Tools. Аргументы отладчика заданы в [.vscode/settings.json](.vscode/settings.json). Фактические запуски выполнены из терминала Linux.

```sh
cmake -S . -B build
cmake --build build
./build/EnvironmentTest
```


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
-- Configuring done (0.8s)
-- Generating done (0.0s)
-- Build files have been written to: ~/aip/EnvironmentTest/build
[ 50%] Building CXX object CMakeFiles/EnvironmentTest.dir/src/main.cpp.o
[100%] Linking CXX executable EnvironmentTest
[100%] Built target EnvironmentTest
EnvironmentTest OK
```

## 1 и 4. Стандарт, версия и диагностика

```sh
cmake -S . -B build/Debug -DCMAKE_BUILD_TYPE=Debug -DENABLE_VERBOSE=OFF
cmake --build build/Debug
./build/Debug/EnvironmentTest
cmake -S . -B build/Release -DCMAKE_BUILD_TYPE=Release -DENABLE_VERBOSE=ON
cmake --build build/Release
./build/Release/EnvironmentTest
```

Значение 201703L соответствует C++17. У GCC 14 этот режим уже установлен по умолчанию. Явная настройка закрепляет стандарт. Макрос NDEBUG отличает две использованные конфигурации. Параметр ENABLE_VERBOSE независимо добавляет путь запуска. Версия 1.2.3 попадает в Version.h из шаблона при конфигурации.


```text
-- The CXX compiler identification is GNU 14.2.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Version 1.2.3, compiler GNU, generator Unix Makefiles
-- Configuring done (0.4s)
-- Generating done (0.0s)
-- Build files have been written to: ~/aip/EnvironmentTest/build/Debug
[ 16%] Building CXX object CMakeFiles/Greeter.dir/src/Greeter.cpp.o
[ 33%] Linking CXX static library libGreeter.a
[ 33%] Built target Greeter
[ 66%] Building CXX object CMakeFiles/EnvironmentTest.dir/src/main.cpp.o
[ 66%] Building CXX object CMakeFiles/EnvironmentTestCli.dir/src/cli.cpp.o
[ 83%] Linking CXX executable EnvironmentTestCli
[100%] Linking CXX executable EnvironmentTest
[100%] Built target EnvironmentTest
[100%] Built target EnvironmentTestCli
EnvironmentTest OK
Version 1.2.3
GCC 14.2.0, __cplusplus=201703, 64 bits, Debug
Arguments: 0
Hello, C++!
-- The CXX compiler identification is GNU 14.2.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Version 1.2.3, compiler GNU, generator Unix Makefiles
-- Configuring done (0.4s)
-- Generating done (0.0s)
-- Build files have been written to: ~/aip/EnvironmentTest/build/Release
[ 16%] Building CXX object CMakeFiles/Greeter.dir/src/Greeter.cpp.o
[ 33%] Linking CXX static library libGreeter.a
[ 33%] Built target Greeter
[ 66%] Building CXX object CMakeFiles/EnvironmentTest.dir/src/main.cpp.o
[ 66%] Building CXX object CMakeFiles/EnvironmentTestCli.dir/src/cli.cpp.o
[ 83%] Linking CXX executable EnvironmentTestCli
[100%] Linking CXX executable EnvironmentTest
[100%] Built target EnvironmentTestCli
[100%] Built target EnvironmentTest
EnvironmentTest OK
Version 1.2.3
GCC 14.2.0, __cplusplus=201703, 64 bits, Release
Executable: build/Release/EnvironmentTest
Arguments: 0
Hello, C++!
```

## 2 и 3. Аргументы и библиотека

Обе программы используют NGreeter::Greet. В Linux после сборки Debug исполняемые файлы лежат в build/Debug рядом с libGreeter.a. Для Release каталог меняется на build/Release. В последнем примере проверено правило Git для библиотеки.

```sh
./build/Debug/EnvironmentTest --help
./build/Debug/EnvironmentTest --name Egor
./build/Debug/EnvironmentTest --name
./build/Debug/EnvironmentTest --oops
# Сразу после каждого запуска
echo $?
./build/Debug/EnvironmentTestCli Egor
git check-ignore build/Debug/libGreeter.a
```


```text
EnvironmentTest OK
Version 1.2.3
GCC 14.2.0, __cplusplus=201703, 64 bits, Debug
Arguments: 1
1: --help
Usage: EnvironmentTest [--name NAME] [--help]
exit=0
EnvironmentTest OK
Version 1.2.3
GCC 14.2.0, __cplusplus=201703, 64 bits, Debug
Arguments: 2
1: --name
2: Egor
Hello, Egor!
exit=0
EnvironmentTest OK
Version 1.2.3
GCC 14.2.0, __cplusplus=201703, 64 bits, Debug
Arguments: 1
1: --name
Invalid or incomplete option: --name
exit=1
EnvironmentTest OK
Version 1.2.3
GCC 14.2.0, __cplusplus=201703, 64 bits, Debug
Arguments: 1
1: --oops
Invalid or incomplete option: --oops
exit=1
Hello, Egor!
build/Debug/libGreeter.a
```

## 5. Разрешение конфликта

Обе ветки меняли одну строку main.cpp. При слиянии сохранены и статус, и приветствие. Ниже вывод слияния, запуск после исправления и граф на момент завершения первой работы. Тег v1.0 отмечает итог трёх работ.


```text
Auto-merging EnvironmentTest/src/main.cpp
CONFLICT (content): Merge conflict in EnvironmentTest/src/main.cpp
Automatic merge failed; fix conflicts and then commit the result.
EnvironmentTest OK
Hello, C++!
* e916715 EnvironmentTest: C++17, аргументы, Greeter, версия и диагностика
*   d5148e4 Объединить приветствие и сообщение о готовности
|\
| * c5120e6 Уточнить приветствие для C++
| * 7da9911 Добавить приветствие
* | 17dde11 Показать готовность окружения
|/
* 92cb251 Исходные проекты из dd-thomas/aip и исключение каталогов сборки
```
