# String Sort Algorithms Comparison

Сравнение обобщённых (QuickSort, MergeSort) и строково-специализированных (StringQuickSort, StringMergeSort, MSD Radix Sort) алгоритмов сортировки строк — по времени и числу посимвольных сравнений на разных типах входных данных: random, reverse, almost sorted, common prefix.

## Как устроено

- [`StringGenerator`](src/StringGenerator.h) — генерирует тестовые наборы строк (вихрь Мерсена)
- [`StringSortTester`](src/StringSortTester.h) — прогоняет каждый алгоритм 7 раз, отбрасывает min/max и усредняет, считает сравнения и время, пишет CSV в `data/sorting_benchmark.csv`

## Как запустить

```bash
g++ -O2 -std=c++17 src/main.cpp -o benchmark && ./benchmark
pip install -r requirements.txt && cd graphics && python plot_builder.py
```

## Результаты

### Время выполнения

![Время выполнения](results/plots/sorting_time_plots.png)

### Количество сравнений

![Количество сравнений](results/plots/sorting_comparisons_plots.png)

> Усреднено по 7 запускам с отбросом min/max.

## Выводы

- Строковые сортировки делают в 5–10 раз меньше сравнений, чем классические QuickSort/MergeSort, — разница растёт с n.
- Сильнее всего это видно на Common Prefix: классические сортировки сравнивают строки целиком и «застревают» в общем префиксе.
- MsdRadixSortWithQuickSort — самый быстрый: линейная сложность по данным плюс переход на QuickSort на маленьких подотрезках.
- Almost Sorted почти не отличается от Random — перемешивается только половина элементов.
