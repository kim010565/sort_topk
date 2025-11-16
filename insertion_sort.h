#pragma once

#include <iostream>

// 插入排序
// 通过构建有序序列，对于未排序的数据，在已排序序列中从后向前扫描，找到相应位置并插入
// 时间复杂度：平均O(n^2)，最好O(n)，最坏O(n^2)
template <typename T>
inline void insertion_sort(T arr[], int len) {
  for (int i = 1; i < len; i++) {
    T key = arr[i];                       //  保存当前待插入元素的值
    int j = i - 1;                        //  j初始化为i的前一个位置，用于向前比较
    while ((j >= 0) && (key < arr[j])) {  //  当j未超出数组范围且当前待插入元素小于前一个元素时
      arr[j + 1] = arr[j];                //  将大于key的元素向后移动一位
      j--;                                //  j向前移动一位，继续比较
    }
    arr[j + 1] = key;  //  将key插入到正确的位置
  }
}