#include <filesystem>
#include <iostream>
#include <vector>

#include "StringGenerator.cpp"
#include "StringSortTester.cpp"

using namespace std;

int main() {
  StringGenerator generator;
  StringSortTester tester;

  vector<int> sizes;

  for (int size = 100; size <= 3000; size += 100) {
    sizes.push_back(size);
  }

  for (int size : sizes) {
    auto randomArr = generator.getRandomArr(size);
    auto reverseArr = generator.getReverseSortedArr(size);
    auto almostArr = generator.getAlmostSortedArr(size);
    auto prefixArr = generator.getSpecialArr(size);

    vector<pair<string, vector<string>>> datasets = {
        {"Random", randomArr},
        {"Reverse", reverseArr},
        {"Almost Sorted", almostArr},
        {"Common Prefix", prefixArr}};

    for (const auto& [type, arr] : datasets) {
      tester.TestQuickSort(arr, size, type);
      tester.TestMergeSort(arr, size, type);
      tester.TestStringQuickSort(arr, size, type);
      tester.TestStringMergeSort(arr, size, type);
      tester.TestMsdRadixSort(arr, size, type);
      tester.TestMsdRadixSortWithQuickSort(arr, size, type);
    }

    cout << "done: " << size << endl;
  }

  std::filesystem::path results_dir = std::filesystem::path(__FILE__)
                                           .parent_path()
                                           .parent_path() /
                                       "results";
  std::filesystem::create_directories(results_dir);
  std::filesystem::path csv_path = results_dir / "sorting_benchmark.csv";
  tester.SaveToCsv(csv_path.string());

  return 0;
}