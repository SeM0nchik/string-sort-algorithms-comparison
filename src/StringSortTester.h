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