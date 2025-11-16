#pragma once

#include <iostream>

// 选择排序
// 每次从待排序的数据中选择最小的元素，放到已排序序列的末尾，直到全部数据排序完成
// 时间复杂度：平均O(n^2)，最好O(n^2)，最坏O(n^2)
template <typename T>
inline void selection_sort(T arr[], int len) {
  for (int i = 0; i < len - 1; i++) {
    int min_idx = i;                       //  初始化最小值索引为当前位置i
    for (int j = (i + 1); j < len; j++) {  //  从i+1位置开始遍历数组，寻找最小值
      if (arr[j] < arr[min_idx]) {         //  如果找到比当前最小值更小的元素，更新最小值索引
        min_idx = j;
      }
    }
    std::swap(arr[i], arr[min_idx]);  //  将找到的最小值与当前位置i的元素交换
  }
}