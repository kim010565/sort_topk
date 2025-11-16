#pragma once

#include <iostream>

// 堆排序
// 堆排序是指利用堆这种数据结构所设计的一种排序算法。堆积是一个近似完全二叉树的结构，并同时满足堆积的性质：即子结点的键值或索引总是小于（或者大于）它的父节点。
// 算法步骤：
// 1、创建一个堆 H[0……n-1]；
// 2、把堆首（最大值）和堆尾互换；
// 3、把堆的尺寸缩小 1，并调用 shift_down(0)，目的是把新的数组顶端数据调整到相应位置；
// 4、重复步骤 2，直到堆的尺寸为1。
// 时间复杂度：O(n*log(n))
template <typename T>
inline void max_heapify(T arr[], int start, int end) {
  int dad = start;        //  父节点索引
  int son = dad * 2 + 1;  //  子节点索引
  while (son <= end) {    //  当子节点在堆范围内时
    if (son + 1 <= end && arr[son] < arr[son + 1])
      son++;                          //  如果右子节点存在且大于左子节点，则选择右子节点
    if (arr[dad] > arr[son])          // 比较父节点与子节点的值
      return;                         //  如果父节点大于子节点，说明已经满足大顶堆的性质，直接返回
    else {                            // 否则，交换父节点和子节点的值，并继续向下调整
      std::swap(arr[dad], arr[son]);  //  交换父节点和子节点的值
      dad = son;                      //  更新父节点位置为当前子节点位置
      son = dad * 2 + 1;              //  计算新的子节点位置
    }
  }
}

template <typename T>
inline void heap_sort(T arr[], int len) {
  for (int i = len / 2 - 1; i >= 0; i--)  //  从最后一个非叶子节点开始，自底向上构建最大堆
    max_heapify(arr, i, len - 1);
  for (int i = len - 1; i > 0; i--) {
    std::swap(arr[0], arr[i]);   //  交换数组第一个元素和当前最后一个元素的位置
    max_heapify(arr, 0, i - 1);  //  对剩下的元素进行堆调整，维持最大堆的性质
  }
}