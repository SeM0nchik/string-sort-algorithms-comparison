#алгоритмы #строки #сортировка 

## Подготовка тестовых данных

Для того, чтобы генерировать рандомные строки был выбран подход с использованием алгоритма вихря Мерсена. Он генерирует индекс в нужном диапозоне, далее из специально созданного словаря `dictionary` берем `char` по этому индексу и так постепенно строим случайную строчку.


## Класс StringGenerator 

```cpp
#ifndef STRINGGENERATOR_H
#define STRINGGENERATOR_H

#include <random>
#include <string>
#include <vector>

class StringGenerator {
 private:
  int32_t seed;
  int32_t amount;
  std::string dictionary;
  int32_t str_length_min;
  int32_t str_length_max;
  int32_t arr_length_min;
  int32_t arr_length_max;

  std::mt19937 gen;

  std::vector<std::string> base_random_arr;
  std::vector<std::string> base_sorted_arr;
  std::vector<std::string> base_reverse_sorted_arr;
  std::vector<std::string> base_almost_sorted_arr;

  std::string generate_next_str();
  void generate_base_arrays();

 public:
  StringGenerator();

  std::vector<std::string> getRandomArr(int size);
  std::vector<std::string> getSortedArr(int size);
  std::vector<std::string> getReverseSortedArr(int size);
  std::vector<std::string> getAlmostSortedArr(int size);
  std::vector<std::string> getSpecialArr(int size);
};

#endif
```

```cpp
#include "StringGenerator.h"

#include <algorithm>
#include <random>
#include <string>
#include <vector>

using namespace std;

StringGenerator::StringGenerator() {
  seed = 1234;
  amount = 100000;
  dictionary =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*("
      ")-.";
  str_length_min = 10;
  str_length_max = 200;
  arr_length_min = 1000;
  arr_length_max = 30000;
  gen.seed(seed);
  generate_base_arrays();
}

string StringGenerator::generate_next_str() {
  uniform_int_distribution<> str_size(str_length_min, str_length_max);
  int32_t size = str_size(gen);
  uniform_int_distribution<> str_chars(0, dictionary.size() - 1);
  string result;
  result.reserve(size);

  for (int32_t i = 0; i < size; ++i) {
    result += dictionary[str_chars(gen)];
  }

  return result;
}

void StringGenerator::generate_base_arrays() {
  base_random_arr.reserve(arr_length_max);
  for (int i = 0; i < arr_length_max; ++i) {
    base_random_arr.push_back(generate_next_str());
  }

  base_sorted_arr = base_random_arr;
  sort(base_sorted_arr.begin(), base_sorted_arr.end());

  base_reverse_sorted_arr = base_sorted_arr;
  sort(base_reverse_sorted_arr.begin(), base_reverse_sorted_arr.end(),
       greater<string>());

  base_almost_sorted_arr = base_sorted_arr;
  int swap_count = arr_length_max / 2;
  for (int i = 0; i < swap_count; ++i) {
    int idx1 = rand() % arr_length_max;
    int idx2 = rand() % arr_length_max;
    swap(base_almost_sorted_arr[idx1], base_almost_sorted_arr[idx2]);
  }
}

vector<string> StringGenerator::getRandomArr(int size) {
  return vector<string>(base_random_arr.begin(),
                        base_random_arr.begin() + size);
}

vector<string> StringGenerator::getSortedArr(int size) {
  return vector<string>(base_sorted_arr.begin(),
                        base_sorted_arr.begin() + size);
}

vector<string> StringGenerator::getReverseSortedArr(int size) {
  return vector<string>(base_reverse_sorted_arr.begin(),
                        base_reverse_sorted_arr.begin() + size);
}

vector<string> StringGenerator::getAlmostSortedArr(int size) {
  return vector<string>(base_almost_sorted_arr.begin(),
                        base_almost_sorted_arr.begin() + size);
}

vector<string> StringGenerator::getSpecialArr(int size) {
  vector<string> result;
  result.reserve(size);

  string common_prefix = "_prefix";
  if (common_prefix.size() >= (size_t)str_length_max) {
    common_prefix = common_prefix.substr(0, str_length_max - 1);
  }

  uniform_int_distribution<> str_size(
      max<int>((int)common_prefix.size() + 1, str_length_min), str_length_max);
  uniform_int_distribution<> str_chars(0, dictionary.size() - 1);

  for (int i = 0; i < size; ++i) {
    int total_len = str_size(gen);
    string s = common_prefix;
    while ((int)s.size() < total_len) {
      s += dictionary[str_chars(gen)];
    }
    result.push_back(s);
  }

  return result;
}
```

## Класс StringSortTester

```cpp
#ifndef STRINGSORTTESTER_H_
#define STRINGSORTTESTER_H_

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

struct BenchmarkResult {
  int size;
  std::string algorithm;
  std::string array_type;
  double time_ms;
  uint64_t comparisons;
};

class StringSortTester {
 public:
  void ResetComparisons();
  uint64_t GetComparisons() const;

  void TestQuickSort(const std::vector<std::string>& base, int size,
                     const std::string& type);
  void TestMergeSort(const std::vector<std::string>& base, int size,
                     const std::string& type);
  void TestStringQuickSort(const std::vector<std::string>& base, int size,
                           const std::string& type);
  void TestStringMergeSort(const std::vector<std::string>& base, int size,
                           const std::string& type);
  void TestMsdRadixSort(const std::vector<std::string>& base, int size,
                        const std::string& type);
  void TestMsdRadixSortWithQuickSort(const std::vector<std::string>& base,
                                     int size, const std::string& type);

  void SaveToCsv(const std::string& filename) const;
  const std::vector<BenchmarkResult>& GetResults() const;

 private:
  bool CompareStrings(const std::string& a, const std::string& b);
  std::pair<bool, int> LcpCompare(const std::string& a, const std::string& b,
                                  int known);
  char GetAt(const std::string& s, int pos);

  void QuickSort(std::vector<std::string>& arr, int l, int r);
  void MergeSort(std::vector<std::string>& arr, int l, int r);
  void StringQuickSort(std::vector<std::string>& arr, int l, int r, int depth);
  void StringMergeSort(std::vector<std::string>& arr, int left, int right);
  void MsdRadixSort(std::vector<std::string>& arr, int l, int r, int pos);
  void MsdRadixSortWithQuickSort(std::vector<std::string>& arr, int l, int r,
                                 int pos);

  uint64_t comparisons_count_ = 0;
  std::vector<BenchmarkResult> results_;
};

#endif  // STRINGSORTTESTER_H_
```

```cpp
#include "StringSortTester.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <utility>
#include <vector>

using std::string;
using std::vector;

namespace {

const int kAlphabetSize = 128;
const int kSwitchLimit = 74;

}  // namespace

void StringSortTester::ResetComparisons() { comparisons_count_ = 0; }

uint64_t StringSortTester::GetComparisons() const { return comparisons_count_; }

bool StringSortTester::CompareStrings(const string& a, const string& b) {
  size_t min_len = std::min(a.size(), b.size());

  for (size_t i = 0; i < min_len; ++i) {
    ++comparisons_count_;
    if (a[i] != b[i]) {
      return a[i] < b[i];
    }
  }

  ++comparisons_count_;
  return a.size() < b.size();
}

std::pair<bool, int> StringSortTester::LcpCompare(const string& a,
                                                  const string& b, int known) {
  size_t min_len = std::min(a.size(), b.size());

  for (size_t i = known; i < min_len; ++i) {
    ++comparisons_count_;
    if (a[i] != b[i]) {
      return {a[i] < b[i], static_cast<int>(i)};
    }
  }

  ++comparisons_count_;
  return {a.size() < b.size(), static_cast<int>(min_len)};
}

char StringSortTester::GetAt(const string& s, int pos) {
  ++comparisons_count_;
  if (pos < static_cast<int>(s.size())) {
    return s[pos];
  }
  return '\0';
}

void StringSortTester::QuickSort(vector<string>& arr, int l, int r) {
  if (l >= r) {
    return;
  }

  string pivot = arr[(l + r) / 2];
  int i = l;
  int j = r;

  while (i <= j) {
    while (CompareStrings(arr[i], pivot)) {
      ++i;
    }
    while (CompareStrings(pivot, arr[j])) {
      --j;
    }
    if (i <= j) {
      std::swap(arr[i], arr[j]);
      ++i;
      --j;
    }
  }

  if (l < j) {
    QuickSort(arr, l, j);
  }
  if (i < r) {
    QuickSort(arr, i, r);
  }
}

void StringSortTester::MergeSort(vector<string>& arr, int l, int r) {
  if (l >= r) {
    return;
  }

  int m = (l + r) / 2;
  MergeSort(arr, l, m);
  MergeSort(arr, m + 1, r);

  vector<string> temp;
  int i = l;
  int j = m + 1;

  while (i <= m && j <= r) {
    if (CompareStrings(arr[i], arr[j])) {
      temp.push_back(arr[i++]);
    } else {
      temp.push_back(arr[j++]);
    }
  }

  while (i <= m) {
    temp.push_back(arr[i++]);
  }
  while (j <= r) {
    temp.push_back(arr[j++]);
  }

  for (int k = 0; k < static_cast<int>(temp.size()); ++k) {
    arr[l + k] = temp[k];
  }
}

void StringSortTester::StringQuickSort(vector<string>& arr, int l, int r,
                                       int depth) {
  if (r - l <= 1) {
    return;
  }

  int lt = l;
  int gt = r - 1;
  int i = l + 1;
  char pivot = GetAt(arr[l], depth);

  while (i <= gt) {
    char current = GetAt(arr[i], depth);
    ++comparisons_count_;

    if (current < pivot) {
      std::swap(arr[i], arr[lt]);
      ++lt;
      ++i;
    } else if (current > pivot) {
      ++comparisons_count_;
      std::swap(arr[i], arr[gt]);
      --gt;
    } else {
      ++comparisons_count_;
      ++i;
    }
  }

  StringQuickSort(arr, l, lt, depth);
  if (pivot != '\0') {
    StringQuickSort(arr, lt, gt + 1, depth + 1);
  }
  StringQuickSort(arr, gt + 1, r, depth);
}

void StringSortTester::StringMergeSort(vector<string>& arr, int left,
                                       int right) {
  if (right - left <= 1) {
    return;
  }

  int mid = left + (right - left) / 2;
  StringMergeSort(arr, left, mid);
  StringMergeSort(arr, mid, right);

  vector<string> temp;
  temp.reserve(right - left);

  int i = left;
  int j = mid;

  while (i < mid && j < right) {
    std::pair<bool, int> result = LcpCompare(arr[i], arr[j], 0);
    bool less = result.first;
    int lcp = result.second;
    (void)lcp;

    if (less) {
      temp.push_back(std::move(arr[i]));
      ++i;
    } else {
      temp.push_back(std::move(arr[j]));
      ++j;
    }
  }

  while (i < mid) {
    temp.push_back(std::move(arr[i]));
    ++i;
  }
  while (j < right) {
    temp.push_back(std::move(arr[j]));
    ++j;
  }

  std::move(temp.begin(), temp.end(), arr.begin() + left);
}

void StringSortTester::MsdRadixSort(vector<string>& arr, int l, int r,
                                    int pos) {
  if (r - l <= 1) {
    return;
  }

  vector<int> count(kAlphabetSize + 2, 0);
  for (int i = l; i < r; ++i) {
    count[static_cast<unsigned char>(GetAt(arr[i], pos)) + 1]++;
  }

  for (int i = 1; i < static_cast<int>(count.size()); ++i) {
    count[i] += count[i - 1];
  }

  vector<int> start = count;
  vector<string> aux(r - l);

  for (int i = l; i < r; ++i) {
    int c = static_cast<unsigned char>(GetAt(arr[i], pos));
    aux[count[c]++] = arr[i];
  }

  for (int i = l; i < r; ++i) {
    arr[i] = aux[i - l];
  }

  for (int i = 1; i <= kAlphabetSize; ++i) {
    int left = l + start[i - 1];
    int right = l + start[i];
    if (right - left > 1) {
      MsdRadixSort(arr, left, right, pos + 1);
    }
  }
}

void StringSortTester::MsdRadixSortWithQuickSort(vector<string>& arr, int l,
                                                 int r, int pos) {
  if (r - l <= 1) {
    return;
  }

  if (r - l < kSwitchLimit) {
    StringQuickSort(arr, l, r, pos);
    return;
  }

  vector<int> count(kAlphabetSize + 2, 0);
  for (int i = l; i < r; ++i) {
    count[static_cast<unsigned char>(GetAt(arr[i], pos)) + 1]++;
  }

  for (int i = 1; i < static_cast<int>(count.size()); ++i) {
    count[i] += count[i - 1];
  }

  vector<int> start = count;
  vector<string> aux(r - l);

  for (int i = l; i < r; ++i) {
    int c = static_cast<unsigned char>(GetAt(arr[i], pos));
    aux[count[c]++] = arr[i];
  }

  for (int i = l; i < r; ++i) {
    arr[i] = aux[i - l];
  }

  for (int i = 1; i <= kAlphabetSize; ++i) {
    int left = l + start[i - 1];
    int right = l + start[i];
    if (right - left > 1) {
      MsdRadixSortWithQuickSort(arr, left, right, pos + 1);
    }
  }
}

static double TrimmedMean(vector<double>& times) {
  std::sort(times.begin(), times.end());
  double sum = 0.0;
  for (int i = 1; i < kNumRuns - 1; ++i) sum += times[i];
  return sum / (kNumRuns - 2);
}

void StringSortTester::TestQuickSort(const vector<string>& base, int size,
                                     const string& type) {
  vector<double> times(kNumRuns);
  for (int r = 0; r < kNumRuns; ++r) {
    vector<string> arr = base;
    ResetComparisons();
    auto t0 = std::chrono::high_resolution_clock::now();
    QuickSort(arr, 0, size - 1);
    auto t1 = std::chrono::high_resolution_clock::now();
    times[r] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  }
  results_.push_back(
      {size, "QuickSort", type, TrimmedMean(times), comparisons_count_});
}

void StringSortTester::TestMergeSort(const vector<string>& base, int size,
                                     const string& type) {
  vector<double> times(kNumRuns);
  for (int r = 0; r < kNumRuns; ++r) {
    vector<string> arr = base;
    ResetComparisons();
    auto t0 = std::chrono::high_resolution_clock::now();
    MergeSort(arr, 0, size - 1);
    auto t1 = std::chrono::high_resolution_clock::now();
    times[r] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  }
  results_.push_back(
      {size, "MergeSort", type, TrimmedMean(times), comparisons_count_});
}

void StringSortTester::TestStringQuickSort(const vector<string>& base, int size,
                                           const string& type) {
  vector<double> times(kNumRuns);
  for (int r = 0; r < kNumRuns; ++r) {
    vector<string> arr = base;
    ResetComparisons();
    auto t0 = std::chrono::high_resolution_clock::now();
    StringQuickSort(arr, 0, size, 0);
    auto t1 = std::chrono::high_resolution_clock::now();
    times[r] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  }
  results_.push_back(
      {size, "StringQuickSort", type, TrimmedMean(times), comparisons_count_});
}

void StringSortTester::TestStringMergeSort(const vector<string>& base, int size,
                                           const string& type) {
  vector<double> times(kNumRuns);
  for (int r = 0; r < kNumRuns; ++r) {
    vector<string> arr = base;
    ResetComparisons();
    auto t0 = std::chrono::high_resolution_clock::now();
    StringMergeSort(arr, 0, size);
    auto t1 = std::chrono::high_resolution_clock::now();
    times[r] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  }
  results_.push_back(
      {size, "StringMergeSort", type, TrimmedMean(times), comparisons_count_});
}

void StringSortTester::TestMsdRadixSort(const vector<string>& base, int size,
                                        const string& type) {
  vector<double> times(kNumRuns);
  for (int r = 0; r < kNumRuns; ++r) {
    vector<string> arr = base;
    ResetComparisons();
    auto t0 = std::chrono::high_resolution_clock::now();
    MsdRadixSort(arr, 0, size, 0);
    auto t1 = std::chrono::high_resolution_clock::now();
    times[r] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  }
  results_.push_back(
      {size, "MsdRadixSort", type, TrimmedMean(times), comparisons_count_});
}

void StringSortTester::TestMsdRadixSortWithQuickSort(const vector<string>& base,
                                                     int size,
                                                     const string& type) {
  vector<double> times(kNumRuns);
  for (int r = 0; r < kNumRuns; ++r) {
    vector<string> arr = base;
    ResetComparisons();
    auto t0 = std::chrono::high_resolution_clock::now();
    MsdRadixSortWithQuickSort(arr, 0, size, 0);
    auto t1 = std::chrono::high_resolution_clock::now();
    times[r] = std::chrono::duration<double, std::milli>(t1 - t0).count();
  }
  results_.push_back({size, "MsdRadixSortWithQuickSort", type,
                      TrimmedMean(times), comparisons_count_});
}

void StringSortTester::SaveToCsv(const string& filename) const {
  std::ofstream file(filename);
  file << "Size,Algorithm,ArrayType,TimeMs,Comparisons\n";
  for (const auto& r : results_) {
    file << r.size << "," << r.algorithm << "," << r.array_type << ","
         << r.time_ms << "," << r.comparisons << "\n";
  }
}

const vector<BenchmarkResult>& StringSortTester::GetResults() const {
  return results_;
}
```


## Результаты сравнения 

### Scaling от 100 до 3000


![[Pasted image 20260523224717.png]]

![[Pasted image 20260523224726.png]]

> Все измерения усреднены: каждый алгоритм запускается 7 раз на одном и том же входе, отбрасываются минимальный и максимальный замер, итоговое значение — среднее оставшихся 5.


## Вывод

| Алгоритм                      | Ожидаемая сложность                          | На график                                                                                                                 |
| ----------------------------- | -------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------- |
| **QuickSort**                 | O(n·L·log n) по сравнениям                   | Ассимптотика  видна на Random/Almost Sorted. На Common Prefix резко растёт — каждое сравнение проходит весь общий префикс |
| **MergeSort**                 | O(n·L·log n) по сравнениям                   | Стабилен, но количество сравнений практически совпадает с QuickSort — L не сокращается                                    |
| **StringQuickSort**           | O(n·log n + N) где N — суммарная длина строк | Сравнений в 5–10 раз меньше, чем у классического QuickSort. На Random данных хорошо видна разница в количестве сравнений  |
| **StringMergeSort**           | O(n·log n + N)                               | По количеству сравнений близок к StringQuickSort, но по времени чуть медленнее из-за аллокаций                            |
| **MsdRadixSort**              | O(N) = O(n·L) в среднем                      | Количество сравнений растёт линейно.                                                                                      |
| **MsdRadixSortWithQuickSort** | O(N) с меньшей константой                    | Самый быстрый по времени по сравнению с другими. Переход на QuickSort в рекурсии хорошо ускоряет работу алгоритма.        |

### Что можно прочитать с графиков

- На **графике времени** прямые линии означают степенную зависимость от n. Все алгоритмы примерно линейны по n·log n, кроме MSD, у которых наклон меньше.
- На **графике сравнений** хорошо видно, что классические QuickSort/MergeSort делают в разы больше символьных операций, чем строковые аналоги — особенно на Common Prefix, где каждое сравнение «застревает» в длинном общем префиксе.
- Разрыв между классическими и строковыми алгоритмами **увеличивается с ростом n**: при n=3000 QuickSort делает ~150k сравнений против ~15k у MsdRadixSortWithQuickSort на Random данных.
- Almost Sorted практически не отличается от Random — это ожидаемо, так как перемешиваем только половину элементов.


## ID посылок

A1m - [375858984](https://dsahse25.contest.codeforces.com/group/SLdI1pWUpC/contest/691754/submission/375858984 "Исходный код")

A1q - [375835409](https://dsahse25.contest.codeforces.com/group/SLdI1pWUpC/contest/691754/submission/375835409 "Исходный код")

A1r - [375852112](https://dsahse25.contest.codeforces.com/group/SLdI1pWUpC/contest/691754/submission/375852112 "Исходный код")

A1rq - [375852148](https://dsahse25.contest.codeforces.com/group/SLdI1pWUpC/contest/691754/submission/375852148 "Исходный код")

## Ссылка на публичный репозиторий

https://github.com/SeM0nchik/string-sort-algorithms-comparison
