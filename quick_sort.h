#pragma once

#include <iostream>

// 快速排序
// 快速排序基于分治法（Divide and Conquer）的思想。
// 它的核心是通过选择一个基准元素（pivot），将列表分为两部分：一部分小于基准元素，另一部分大于基准元素，然后递归地对这两部分进行排序。
// 时间复杂度：O(n*log(n))；需要额外的存储空间
struct range_t {  //  定义一个名为range_t的结构体，用于表示一个范围
  int start, end;
  range_t(int s = 0, int e = 0) {
    start = s, end = e;
  }
};

template <typename T>
inline void quick_sort(T arr[], int len) {
  range_t r[len];  //  创建一个范围数组，用于存储待排序的子数组范围
  int p = 0;
  r[p++] = range_t(0, len - 1);    //  将整个数组的范围(0到len-1)加入范围数组
  while (p) {                      //  当范围数组不为空时，继续处理
    range_t range = r[--p];        //  从范围数组中取出一个范围进行处理
    if (range.start >= range.end)  //  如果范围的起始位置大于等于结束位置，跳过处理
      continue;
    T mid = arr[range.end];                         //  选择子数组的最后一个元素作为基准值
    int left = range.start, right = range.end - 1;  //  初始化左右指针，left指向范围起始位置，right指向范围结束的前一个位置
    while (left < right) {                          //  当左指针小于右指针时，继续进行分区操作
      while (arr[left] < mid && left < right)       //  移动左指针，直到找到大于等于mid的元素或到达右指针位置
        left++;
      while (arr[right] >= mid && left < right)  //  移动右指针，直到找到小于mid的元素或到达左指针位置
        right--;
      std::swap(arr[left], arr[right]);  //  交换左右指针所指的元素，将小于mid的元素移到左边，大于等于mid的元素移到右边
    }
    if (arr[left] >= arr[range.end])         //  判断left位置元素与范围结束位置元素的大小关系
      std::swap(arr[left], arr[range.end]);  //  如果left位置元素大于等于结束位置元素，则交换它们
    else
      left++;                                 //  否则，左指针右移一位
    r[p++] = range_t(range.start, left - 1);  //  将当前范围分成两部分，分别加入递归处理队列     第一部分：从起始位置到left的前一个位置
    r[p++] = range_t(left + 1, range.end);
  }
}