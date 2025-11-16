#pragma once

#include <iostream>

// 冒泡排序
// 通过重复地遍历待排序的列表，比较相邻的元素并交换它们的位置来实现排序。该算法的名称来源于较小的元素会像"气泡"一样逐渐"浮"到列表的顶端。
// 时间复杂度：平均O(n^2)，最好O(n)，最坏O(n^2)
template <typename T>
inline void bubble_sort(T arr[], int len) {
  for (int i = 0; i < len - 1; i++) {
    bool swapped = false;
    for (int j = 0; j < (len - 1 - i); j++) {
      if (arr[j] > arr[j + 1]) {  // 比较相邻的元素，把最大的元素沉底（较小的元素通过遍历i逐渐“浮”到顶端）
        std::swap(arr[j], arr[j + 1]);
        swapped = true;
      }
    }
    if (!swapped) {  // 如果遍历j没有发生交换，说明已经有序
      break;
    }
  }
}