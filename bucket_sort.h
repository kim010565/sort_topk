#pragma once

#include <iostream>
#include <vector>

// 桶排序
// 桶排序是一种分布式排序算法，它将待排序的元素分配到若干个桶（Bucket）中，然后对每个桶中的元素进行排序，最后将所有桶中的元素按顺序合并。
// 算法步骤：
// 1、初始化桶：根据数据的范围和分布，创建若干个桶。
// 2、分配元素：遍历待排序的列表，将每个元素分配到对应的桶中。
// 3、排序每个桶：对每个桶中的元素进行排序（可以使用插入排序、快速排序等）。
// 4、合并桶：将所有桶中的元素按顺序合并，得到最终排序结果。
// 时间复杂度：O(n + k * m log m)，其中n是列表长度，k是桶的数量，m是每个桶的平均元素数量；需要额外的存储空间
template <typename T>
inline void bucket_sort(T arr[], int len, int bucket_size = 10) {
  // 找到最小值和最大值
  T min_value = arr[0];
  T max_value = arr[0];
  for (int i = 1; i < len; i++) {
    if (arr[i] < min_value) {
      min_value = arr[i];
    }
    if (arr[i] > max_value) {
      max_value = arr[i];
    }
  }

  // 初始化桶
  int bucket_count = (int)(max_value - min_value) / bucket_size + 1;
  std::vector<T> *buckets = new std::vector<T>[bucket_count];

  // 分配元素到桶中
  for (int i = 0; i < len; i++) {
    int bucket_index = (int)(arr[i] - min_value) / bucket_size;
    buckets[bucket_index].push_back(arr[i]);
  }

  // 对每个桶进行排序（使用插入排序）
  for (int i = 0; i < bucket_count; i++) {
    for (int j = 1; j < buckets[i].size(); j++) {
      T key = buckets[i][j];
      int k = j - 1;
      while (k >= 0 && buckets[i][k] > key) {
        buckets[i][k + 1] = buckets[i][k];
        k--;
      }
      buckets[i][k + 1] = key;
    }
  }

  // 合并桶中的元素
  int index = 0;
  for (int i = 0; i < bucket_count; i++) {
    for (int j = 0; j < buckets[i].size(); j++) {
      arr[index++] = buckets[i][j];
    }
  }

  // 释放内存
  delete[] buckets;
}