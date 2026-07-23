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
const int kNumRuns = 7;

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