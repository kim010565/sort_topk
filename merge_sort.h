#pragma once

#include <iostream>

// 归并排序
// 归并排序的核心思想是将一个大问题分解成若干个小问题，分别解决这些小问题，然后将结果合并起来，最终得到整个问题的解。具体到排序问题，归并排序的步骤如下：
// 分解（Divide）：将待排序的数组分成两个子数组，每个子数组包含大约一半的元素。
// 解决（Conquer）：递归地对每个子数组进行排序。
// 合并（Combine）：将两个已排序的子数组合并成一个有序的数组。
// 通过不断地分解和合并，最终整个数组将被排序。
// 时间复杂度：O(n*log(n))；需要额外的存储空间
template <typename T>
inline void merge_sort(T arr[], int len) {
  T *a = arr;                                               //  指向原始数组的指针
  T *b = new T[len];                                        //  创建临时数组用于归并操作
  for (int seg = 1; seg < len; seg += seg) {                //  外层循环控制归并的段大小，每次循环段大小翻倍
    for (int start = 0; start < len; start += seg + seg) {  //  内层循环控制每次归并的起始位置
      int low = start, mid = std::min(start + seg, len), high = std::min(start + seg + seg, len);
      int k = low;                                                   //  初始化变量k为low，用于后续遍历数组
      int start1 = low, end1 = mid;                                  //  定义第一个子数组的起始和结束索引
      int start2 = mid, end2 = high;                                 //  定义第二个子数组的起始和结束索引
      while (start1 < end1 && start2 < end2)                         //  当两个子数组都还有元素时
        b[k++] = a[start1] < a[start2] ? a[start1++] : a[start2++];  //  比较两个子数组的当前元素，将较小的元素放入辅助数组b中，并移动相应子数组的指针
      while (start1 < end1)                                          //  当第一个子数组还有元素时，将元素复制到辅助数组b中
        b[k++] = a[start1++];
      while (start2 < end2)  //  当第二个子数组还有元素时，将元素复制到辅助数组b中
        b[k++] = a[start2++];
    }
    T *temp = a;  //  交换指针a和b，使得a指向已排序的数组
    a = b;
    b = temp;
  }
  if (a != arr) {  //  如果当前排序后的数组a不是原始数组arr，则将a中的元素复制回arr
    for (int i = 0; i < len; i++)
      b[i] = a[i];
    b = a;
  }
  delete[] b;  //  释放辅助数组b的内存
}