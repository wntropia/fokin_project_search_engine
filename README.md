# Поисковик по документам

Консольное приложение на C++17. Ищет слова в содержимом документов из CSV, JSON и Excel.

## Требования

- CMake 3.15 и новее, Git и доступ к GitHub при первой сборке
- Компилятор с поддержкой C++17

## Сборка

CMake сам скачает nlohmann/json и OpenXLSX.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Запуск

Linux и macOS

```bash
./build/apps/search --docs data/pets.csv data/pets.json data/pets.xlsx --query "cat milk" --top 2
```

Windows (MinGW)

```powershell
.\build\apps\search.exe --docs data\pets.csv data\pets.json data\pets.xlsx --query "cat milk" --top 2
```

При сборке через Visual Studio исполняемый файл лежит в `build/apps/Release/`.

В `--query` передаётся запрос. Регистр и повторы слов в запросе не учитываются.
Например, для запроса `cat CAT milk` в первом документе из `pets.csv` будет 5 совпадений, во втором одно.

Документы сортируются по убыванию числа совпадений. При равенстве сохраняется исходный порядок.
Параметр `--top K` ограничивает число результатов. Без него выводятся все документы с совпадениями.

## Исправление опечаток

Словарь строится по содержимому всех документов. Если слова нет в словаре, программа ищет ближайшее
по расстоянию Левенштейна. Допускается до двух правок. При равном расстоянии выбирается более частое
слово, а при равной частоте первое по алфавиту. Если подходящего слова нет, программа выводит
`excluded` и пропускает его. Совпавшие после исправления слова учитываются один раз.

Пример запуска с опечаткой из корня проекта в PowerShell (CLion, Debug)

```powershell
.\cmake-build-debug\apps\search.exe --docs data\pets.csv --query "Cat milc" --top 2
```

```text
corrected: milc -> milk
1. pets.csv - "Cat and milk"
cat: 3, milk: 2
total: 5 of 15 tokens (33.33%)

2. pets.csv - "Walk"
cat: 1, milk: 0
total: 1 of 15 tokens (6.67%)
```

Процент считается от числа слов в содержимом документа. Заголовок в поиске не участвует.

## Входные файлы

После `--docs` можно указать несколько файлов через пробел.
В первой строке CSV и первого листа Excel должны быть колонки `title` и `content` в любом порядке.
В CSV поля с запятыми нужно заключать в двойные кавычки.

В JSON ожидается массив объектов с полями `title` и `content`.

## Как добавить новый формат

1. Унаследовать новый класс от `DocumentReader` в `include/search/reader.hpp`.
2. Реализовать метод `read` в отдельном файле в `src/` и добавить файл в `search_lib` в CMakeLists.txt.
3. Создать объект нового класса и добавить его вместе с расширением
      в таблицу `readers` в функции `getReader` в `src/reader.cpp`.
