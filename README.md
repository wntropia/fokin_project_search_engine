# Поисковик по документам

Консольное приложение на C++17. Пока читает CSV и выводит документы в порядке загрузки.

## Требования

- CMake 3.14 и новее
- Компилятор с поддержкой C++17

## Сборка

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Запуск

Linux и macOS

```bash
./build/apps/search --docs data/pets.csv
```

Windows (MinGW)

```powershell
.\build\apps\search.exe --docs data\pets.csv
```

При сборке через Visual Studio исполняемый файл лежит в `build/apps/Release/`.

После `--docs` можно указать несколько файлов через пробел.
В первой строке CSV должны быть колонки `title` и `content` в любом порядке.
Поля с запятыми нужно заключать в двойные кавычки.

## Как добавить новый формат

1. Унаследовать новый класс от `DocumentReader` в `include/search/reader.hpp`.
2. Реализовать метод `read` в отдельном файле в `src/` и добавить файл в `search_lib` в CMakeLists.txt.
3. Добавить проверку расширения и вернуть соответствующий объект в `getReader` в `src/reader.cpp`.
