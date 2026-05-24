# String Sorting Algorithms Research

Практическое исследование производительности стандартных и специализированных алгоритмов сортировки строк.

## Описание проекта

В проекте проводится эмпирическое сравнение алгоритмов сортировки строк:

- стандартных comparison-based алгоритмов;
- специализированных алгоритмов сортировки строк, использующих свойства общих префиксов и посимвольной обработки.

Для каждого алгоритма измеряются:

- время выполнения;
- количество посимвольных сравнений.

Исследование проводится на различных типах входных данных:

- случайные массивы;
- обратно отсортированные массивы;
- почти отсортированные массивы.

---

# Структура проекта

```text
project/
│
├── include/
│   ├── CompareCounter.h
│   ├── StringGenerator.h
│   ├── StringSortTester.h
│   └── SortAlgorithms.h
│
├── src/
│   └── main.cpp
│
├── results/
│   ├── results.csv
│   ├── time_random.png
│   ├── time_reversed.png
│   ├── time_almost.png
│   ├── comparisons_random.png
│   ├── comparisons_reversed.png
│   └── comparisons_almost.png
│
├── plot_results.py
│
└── README.md