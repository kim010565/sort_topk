#pragma once

#include <iostream>

// 希尔排序
// 先将整个待排序的记录序列分割成为若干子序列分别进行直接插入排序，待整个序列中的记录"基本有序"时，再对全体记录进行依次直接插入排序
// 时间复杂度：平均O(n*log(n))，最好O(n*log(n))，最坏O(n^2)
template <typename T>
inline void shell_sort(T arr[], int len) {
  int h = 1;             //  初始化间隔h，初始值为1
  while (h < len / 3) {  //  计算最大间隔，使用Knuth序列公式：h = 3*h + 1   确保h不超过数组长度的1/3
    h = 3 * h + 1;
  }
  while (h >= 1) {                                              //  当间隔h大于等于1时，继续排序
    for (int i = h; i < len; i++) {                             //  从h开始，对每个元素进行插入排序
      for (int j = i; j >= h && arr[j] < arr[j - h]; j -= h) {  //  对每个子数组进行插入排序
        std::swap(arr[j], arr[j - h]);
      }
    }
    h = h / 3;  //  缩小间隔，继续排序
  }
}