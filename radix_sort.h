#pragma once

#include <iostream>
#include <vector>

// 基数排序
// 基数排序是一种非比较型的排序算法，它通过逐位比较元素的每一位（从最低位到最高位）来实现排序。
// 基数排序的核心思想是将整数按位数切割成不同的数字，然后按每个位数分别进行排序。
// 算法步骤：
// 1、确定最大位数：找到列表中最大数字的位数，确定需要排序的轮数。
// 2、按位排序：从最低位开始，依次对每一位进行排序（通常使用计数排序或桶排序作为子排序算法）。
// 3、合并结果：每一轮排序后，更新列表的顺序，直到所有位数排序完成。
// 时间复杂度：O(n * k)，其中k是最大数字的位数；需要额外的存储空间
// 仅适合数据范围较小的整数排序。对于浮点数基数排序需要先进行预处理，将浮点数转换为整数。
constexpr int RADIX_SIZE = 4;  // 基数排序的基数大小
template <typename T>
inline int maxbit(T data[], int n)  // 求数据的最大位数
{
  // 先求出最大数，再求其位数
  T maxData = data[0];
  for (int i = 1; i < n; ++i) {
    if (maxData < data[i])
      maxData = data[i];
  }
  int d = 1;
  T p = RADIX_SIZE;  // 用于计算位数的基数
  while (maxData >= p) {
    maxData /= RADIX_SIZE;
    ++d;
  }
  return d;
}

// 把浮点数转为整数表示，转换后满足if f1 < f2 then convert(f1) < convert(f2)
inline uint32_t convert(float v) {
  uint32_t x = *(uint32_t *)(&v);
  uint32_t mask = (x & 0x80000000) ? 0xffffffff : 0x80000000;
  return (v == v) ? (x ^ mask) : 0xffffffff;  //  处理NaN值，正常数则应用异或操作
}

// 把整数表示转回浮点数
inline float deconvert(uint32_t v) {
  uint32_t mask = (v & 0x80000000) ? 0x80000000 : 0xffffffff;
  v = (v ^ mask);
  return *(float *)(&v);
}

template <typename T>
inline void radix_sort(T arr[], int len) {
  if constexpr (std::is_floating_point_v<T>) {  // 浮点数排序：先转换为整数，排序后再转换回来
    uint32_t *temp = new uint32_t[len];         //  创建临时数组用于存储转换后的整数
    for (int i = 0; i < len; i++) {
      temp[i] = convert(arr[i]);  //  将浮点数转换为整数表示
    }
    radix_sort(temp, len);  // 调用整数版本
    for (int i = 0; i < len; i++) {
      arr[i] = deconvert(temp[i]);  //  将排序后的整数转换回浮点数
    }
    delete[] temp;                     //  释放临时数组内存
  } else {                             // 整数排序实现
    int d = maxbit(arr, len);          //  计算数组中最大数字的位数
    int *tmp = new int[len];           //  创建一个临时数组tmp，用于存储排序过程中的中间结果
    int *count = new int[RADIX_SIZE];  //  创建一个计数数组count，用于记录每个数字出现的次数
    int radix = 1;                     //  初始化基数radix为1
    for (int i = 1; i <= d; i++) {
      for (int j = 0; j < RADIX_SIZE; j++) {  //  循环初始化计数数组count，将所有元素置为0
        count[j] = 0;
      }
      for (int j = 0; j < len; j++) {           //  遍历数组arr，统计每个数字出现的次数
        int k = (arr[j] / radix) % RADIX_SIZE;  //  获取当前数字的指定位数
        count[k]++;                             //  对应数字的计数器加1
      }
      for (int j = 1; j < RADIX_SIZE; j++) {  //  计算每个数字的位置范围，将计数数组转换为累积计数数组
        count[j] = count[j - 1] + count[j];   //  当前数字的位置 = 前一个数字的位置 + 前一个数字的计数
      }
      for (int j = len - 1; j >= 0; j--) {      //  从后向前遍历数组arr，将元素放入临时数组tmp中的正确位置
        int k = (arr[j] / radix) % RADIX_SIZE;  //  获取当前数字的指定位数
        tmp[count[k] - 1] = arr[j];             //  将元素放入临时数组的正确位置
        count[k]--;                             //  对应数字的计数器减1
      }
      for (int j = 0; j < len; j++) {  // 将排序后的临时数组tmp复制回原数组arr
        arr[j] = tmp[j];
      }
      radix = radix * RADIX_SIZE;
    }
    delete[] tmp;    //   释放临时数组tmp的内存
    delete[] count;  //   释放计数数组count的内存
  }
}