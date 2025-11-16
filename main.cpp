#include "bitonic_sort.h"
#include "bubble_sort.h"
#include "bucket_sort.h"
#include "counting_sort.h"
#include "heap_sort.h"
#include "insertion_sort.h"
#include "merge_sort.h"
#include "quick_sort.h"
#include "radix_sort.h"
#include "selection_sort.h"
#include "shell_sort.h"

int main(int argc, char **argv) {
  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    bubble_sort(arrf, len);
    printf("bubble_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    selection_sort(arrf, len);
    printf("selection_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    insertion_sort(arrf, len);
    printf("insertion_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    shell_sort(arrf, len);
    printf("shell_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    merge_sort(arrf, len);
    printf("merge_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    quick_sort(arrf, len);
    printf("quick_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    heap_sort(arrf, len);
    printf("heap_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    int arrf[] = {17, 19, 0, 2, 10, 12, 0, 19, 1, 25, 29, 4, 24, 5};
    int sorted_arr[14];
    int len = (int)sizeof(arrf) / sizeof(*arrf);
    counting_sort(arrf, sorted_arr, len, 50);
    printf("counting_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%d ", sorted_arr[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    bucket_sort(arrf, len);
    printf("bucket_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    // int arrf[] = {17, 19, 0, 2, 10, 12, 0, 19, 1, 25, 29, 4, 24, 5};
    // int len = (int)sizeof(arrf) / sizeof(*arrf);
    // radix_sort(arrf, len);
    // printf("radix_sort: ");
    // for (int i = 0; i < len; i++) {
    //   printf("%d ", arrf[i]);
    // }
    // printf("\n");
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    radix_sort(arrf, len);
    printf("radix_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  {
    float arrf[] = {17.5, 19.1, -0.6, 1.9, 10.5, 12.4, -3.8, 19.7, 1.5, 25.4, 28.6, 4.4, 23.8, 5.4};
    int len = (float)sizeof(arrf) / sizeof(*arrf);
    bitonic_sort(arrf, len);
    printf("bitonic_sort: ");
    for (int i = 0; i < len; i++) {
      printf("%f ", arrf[i]);
    }
    printf("\n");
  }

  return 0;
}