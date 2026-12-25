#pragma once
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>
namespace NBenchmark {
using std::size_t;
using std::vector;
template <class T, class Compare = std::less<T>>
void BubbleSortClassic(vector<T> &a, Compare less = {}) {
  if (a.size() < 2)
    return;
  for (size_t i = 1; i < a.size(); ++i)
    for (size_t j = 1; j < a.size(); ++j)
      if (less(a[j], a[j - 1])) {
        using std::swap;
        swap(a[j], a[j - 1]);
      }
}
template <class T, class Compare = std::less<T>>
void BubbleSortOptimized(vector<T> &a, Compare less = {}) {
  for (size_t end = a.size(); end > 1; --end) {
    bool changed = false;
    for (size_t j = 1; j < end; ++j)
      if (less(a[j], a[j - 1])) {
        using std::swap;
        swap(a[j], a[j - 1]);
        changed = true;
      }
    if (!changed)
      break;
  }
}
template <class T, class Compare = std::less<T>>
void InsertionSort(vector<T> &a, Compare less = {}) {
  for (size_t i = 1; i < a.size(); ++i)
    for (size_t j = i; j && less(a[j], a[j - 1]); --j) {
      using std::swap;
      swap(a[j], a[j - 1]);
    }
}
template <class T, class Compare = std::less<T>>
void SelectionSort(vector<T> &a, Compare less = {}) {
  for (size_t i = 0; i < a.size(); ++i) {
    size_t m = i;
    for (size_t j = i + 1; j < a.size(); ++j)
      if (less(a[j], a[m]))
        m = j;
    if (i != m) {
      using std::swap;
      swap(a[i], a[m]);
    }
  }
}
template <class T, class Compare = std::less<T>>
void StdSort(vector<T> &a, Compare less = {}) {
  std::sort(a.begin(), a.end(), less);
}
template <class T, class Compare = std::less<T>>
void MergeSort(vector<T> &a, Compare less = {}) {
  auto buffer = a;
  for (size_t w = 1; w < a.size(); w *= 2) {
    for (size_t i = 0; i < a.size(); i += 2 * w) {
      auto b = a.begin();
      std::merge(b + i, b + std::min(i + w, a.size()),
                 b + std::min(i + w, a.size()),
                 b + std::min(i + 2 * w, a.size()), buffer.begin() + i, less);
    }
    a.swap(buffer);
  }
}
template <class T, class C>
void PartitionSort(vector<T> &a, size_t l, size_t r, C less, bool median) {
  while (r - l > 1) {
    size_t last = r - 1;
    if (median && r - l > 2) {
      size_t mid = l + (r - l) / 2;
      if (less(a[mid], a[l]))
        std::swap(a[mid], a[l]);
      if (less(a[last], a[l]))
        std::swap(a[last], a[l]);
      if (less(a[mid], a[last]))
        std::swap(a[mid], a[last]);
    }
    size_t pivot = l;
    for (size_t j = l; j < last; ++j)
      if (less(a[j], a[last])) {
        if (j != pivot)
          std::swap(a[j], a[pivot]);
        ++pivot;
      }
    std::swap(a[pivot], a[last]);
    // Рекурсия только по меньшей части ограничивает глубину стека.
    if (pivot - l < last - pivot) {
      PartitionSort(a, l, pivot, less, median);
      l = pivot + 1;
    } else {
      PartitionSort(a, pivot + 1, r, less, median);
      r = pivot;
    }
  }
}
template <class T, class C = std::less<T>>
void QuickSort(vector<T> &a, C less = {}) {
  PartitionSort(a, 0, a.size(), less, false);
}
template <class T, class C = std::less<T>>
void QuickSortMedian(vector<T> &a, C less = {}) {
  PartitionSort(a, 0, a.size(), less, true);
}
template <class T, class C>
void SiftDown(vector<T> &a, size_t i, size_t n, C less) {
  while (2 * i + 1 < n) {
    size_t child = 2 * i + 1;
    if (child + 1 < n && less(a[child], a[child + 1]))
      ++child;
    if (!less(a[i], a[child]))
      break;
    std::swap(a[i], a[child]);
    i = child;
  }
}
template <class T, class C = std::less<T>>
void HeapSort(vector<T> &a, C less = {}) {
  for (size_t i = a.size() / 2; i > 0; --i)
    SiftDown(a, i - 1, a.size(), less);
  for (size_t n = a.size(); n > 1; --n) {
    std::swap(a[0], a[n - 1]);
    SiftDown(a, 0, n - 1, less);
  }
}
} // namespace NBenchmark
