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
