#pragma once

#include <iostream>

// 计数排序
// 核心思想是通过统计每个元素的出现次数，然后根据统计结果将元素放回正确的位置
// 算法步骤：
// 1、创建一个堆 H[0……n-1]；
// 2、把堆首（最大值）和堆尾互换；
// 3、把堆的尺寸缩小 1，并调用 shift_down(0)，目的是把新的数组顶端数据调整到相应位置；
// 4、重复步骤 2，直到堆的尺寸为1。
// 时间复杂度：O(n + k)，其中 n 是列表长度，k 是数据的范围大小; 仅适用于整数或有限范围内的数据
inline void counting_sort(int arr[], int sorted_arr[], int len, int max_value = 100) {
  int *count_arr = new int[max_value + 1];
  for (int i = 0; i < (max_value + 1); i++) {  // 初始化计数数组
    count_arr[i] = 0;
  }
  for (int i = 0; i < len; i++) {  // 统计每个元素的出现次数
    count_arr[arr[i]]++;
  }
  for (int i = 1; i < (max_value + 1); i++) {  // 累加计数数组，得到每个元素的最终位置
    count_arr[i] += count_arr[i - 1];
  }
  for (int i = len; i > 0; i--) {  // 反向遍历原始列表，将元素放入结果数组
    sorted_arr[--count_arr[arr[i - 1]]] = arr[i - 1];
  }
  delete[] count_arr;
}