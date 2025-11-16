#pragma once

#include <cmath>
#include <iostream>
#include <limits>

// 比较并交换，保证a <= b
template <typename T>
inline void compare_and_swap(T &a, T &b) {
  T temp = a;
  a = std::min(a, b);
  b = std::max(temp, b);
}

// 双调排序
// 时间复杂度：O(n*(log(n)^2))
template <typename T>
inline void bitonic_sort(T arr[], int len) {
  int n = pow(2, ceil(log2(len)));  //  计算大于等于len的最小2的幂次方
  T *sort_data = new T[n];          //  分配足够大的空间用于排序
  for (int i = 0; i < len; ++i) {   // 复制原始数据到新分配的空间中
    sort_data[i] = arr[i];
  }
  for (int i = len; i < n; ++i) {  //  将超出原始数据长度的位置填充为数据类型的最大值
    sort_data[i] = std::numeric_limits<T>::max();
  }
  // 双调排序算法的实现
  for (int size = 2; size <= n; size <<= 1) {                //  size表示当前排序的区间大小，从2开始，每次翻倍，直到覆盖整个数组
    for (int stride = size / 2; stride > 0; stride >>= 1) {  //  步长初始化为size的一半，每次右移一位（除以2）
      for (int i = 0; i < n; ++i) {
        int partner = i ^ stride;                                //  通过异或运算确定配对元素的位置
        if (partner > i) {                                       //  确保每对元素只比较一次
          if ((i & size) == 0) {                                 //  判断当前元素是否属于双调序列的前半部分
            compare_and_swap(sort_data[i], sort_data[partner]);  //  如果是前半部分，按升序比较交换
          } else {
            compare_and_swap(sort_data[partner], sort_data[i]);  //  如果是后半部分，按降序比较交换
          }
        }
      }
    }
  }
  for (int i = 0; i < len; ++i) {  // 将排序后的数据复制回原数组
    arr[i] = sort_data[i];
  }
  delete[] sort_data;  //  释放临时排序数组所占用的内存
}