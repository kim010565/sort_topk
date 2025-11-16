# sort & top-k
## 常用排序算法
参考：https://www.runoob.com/w3cnote/ten-sorting-algorithm.html
- 冒泡排序
- 选择排序
- 插入排序
- 希尔排序
- 归并排序
- 快速排序
- 堆排序
- 计数排序
- 桶排序
- 基数排序

## 双调排序
双调排序的基本概念有两个：双调序列和 Batcher 定理。
双调排序特别适合GPU、FPGA等做并行计算。
### 双调序列
双调序列是由两个单调性相反的非严格单调序列构成的序列（非严格指的是可以出现重复元素，或者NaN不参与排序）。比如，（23，10，8，3，5，7，7，8）。
### Batcher 定理
将任意一个长为2n的双调序列A分为等长的两半：X和Y，将X中的元素与Y中的元素一一按原序比较，即a[i]与a[i + n] (i < n)比较，将较大者放入MAX序列，较小者放入MIN序列。则得到的MAX和MIN序列仍然是双调序列，并且MAX序列中的任意一个元素不小于MIN序列中的任意一个元素。
### 大概步骤
1、 任意序列生成双调序列（bitonic merge）
将两个相邻的，单调性相反的单调序列看作一个双调序列，每次将这两个相邻的，单调性相反的单调序列merge生成一个新的双调序列。
2、 双调序列排序（bitonic sort）
假设已经有一个双调序列，则根据Batcher定理，将该序列划分成2个双调序列，然后继续对每个双调序列递归划分，得到更短的双调序列，直到得到的子序列长度为1为止。这时的输出序列按单调递增顺序排列。
![bitonic merge & bitonic sort](./images/bitonic_merge_sort.png)

## 基数排序
原始的基数排序仅适合数据范围较小的整数排序。对于浮点数基数排序需要先进行预处理，将浮点数转换为整数。
### 浮点数比较
IEEE 754 FP32表示：S(1 bit) + Exponent(8 bits) + Mantissa(23 bits)
使用下面函数进行转换
```
// 把浮点数转为整数表示，转换后满足if f1 < f2 then convert(f1) < convert(f2)
inline uint32_t convert(float v) {
  uint32_t x = *(uint32_t *)(&v);
  uint32_t mask = (x & 0x80000000) ? 0xffffffff : 0x80000000;
  return (v == v) ? (x ^ mask) : 0xffffffff;
}
```
原理：负数按位取反，首位变为0，并且满足单调性，负数越大，取反后也越大。正数首位变为1（无符号数）单调递增。这样正数和负数都可以在uint32_t中进行有效排序。

## numpy中的排序&Top-K算法
numpy中使用"快速排序"+"双调排序"+"AVX指令"实现排序&Top-K算法：
具体参考：https://github.com/numpy/x86-simd-sort/blob/main/src/xss-network-qsort.hpp
Tips：
1）先使用"快速排序"获取基准元素（pivot）进行分段，每段内使用"双调排序"进行排序。
2）长度32以下的排序网络可以参考：https://github.com/numpy/x86-simd-sort/blob/main/src/xss-optimal-networks.hpp

## pytorch中的排序&Top-K算法
pytorch中，
1、排序
具体参考：https://github.com/pytorch/pytorch/blob/main/aten/src/ATen/native/cuda/Sort.cu
Tips：
1）当长度<=32时，使用"双调排序"+"CUDA"实现排序算法;
2）当长度<=128时，使用"归并排序"+"CUDA"实现排序算法；
3）当长度>128时，使用"基数排序"+"CUDA"实现排序算法。

2、Top-K
使用"基数选择"+"CUDA"实现Top-K算法。
具体参考：https://github.com/pytorch/pytorch/blob/main/aten/src/ATen/native/cuda/SortingRadixSelect.cuh
Tips：
1）代码中使用__ballot + __popc指令来加速一个warp内的计数；
2）使用atomicAdd来完成warp间的计数累加。