#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
 
#define N 16
 
typedef struct {
    const char *name;
    int cmpCount;   // 关键字比较次数
    int moveCount;  // 记录移动次数
} SortStat;
 
// 打印数组当前状态
void printArray(const int a[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%2d ", a[i]);
    }
    printf("\n");
}
 
// 复制原始数组
void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}
 
// 1. 直接插入排序
void insertionSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    printf("\n【1. 直接插入排序】\n");
    for (int i = 1; i < n; i++) {
        int key = a[i];
        stat->moveCount++;
        int j = i - 1;
        while (j >= 0) {
            stat->cmpCount++;
            if (a[j] > key) {
                a[j + 1] = a[j];
                stat->moveCount++;
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = key;
        stat->moveCount++;
        if (i <= 3 || i == n - 1) {
            printf("  第 %2d 趟: ", i);
            printArray(a, n);
        } else if (i == 4) {
            printf("  ... (中间趟次略) ...\n");
        }
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 2. 简单选择排序
void selectionSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    printf("\n【2. 简单选择排序】\n");
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            stat->cmpCount++;
            if (a[j] < a[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            int tmp = a[i];
            a[i] = a[minIdx];
            a[minIdx] = tmp;
            stat->moveCount += 3;
        }
        if (i < 3 || i == n - 2) {
            printf("  第 %2d 趟: ", i + 1);
            printArray(a, n);
        } else if (i == 3) {
            printf("  ... (中间趟次略) ...\n");
        }
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 3. 冒泡排序
void bubbleSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    printf("\n【3. 冒泡排序】\n");
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            stat->cmpCount++;
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                stat->moveCount += 3;
                swapped = 1;
            }
        }
        if (i < 3 || !swapped || i == n - 2) {
            printf("  第 %2d 趟: ", i + 1);
            printArray(a, n);
        } else if (i == 3) {
            printf("  ... (中间趟次略) ...\n");
        }
        if (!swapped) break;
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 4. 双向冒泡排序（鸡尾酒排序）
void cocktailSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    printf("\n【4. 双向冒泡排序】\n");
    int left = 0, right = n - 1, pass = 0;
    while (left < right) {
        int swapped = 0;
        pass++;
        // 从左向右冒泡，将最大值移至右端
        for (int j = left; j < right; j++) {
            stat->cmpCount++;
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                stat->moveCount += 3;
                swapped = 1;
            }
        }
        right--;
        // 从右向左冒泡，将最小值移至左端
        for (int j = right; j > left; j--) {
            stat->cmpCount++;
            if (a[j - 1] > a[j]) {
                int tmp = a[j - 1];
                a[j - 1] = a[j];
                a[j] = tmp;
                stat->moveCount += 3;
                swapped = 1;
            }
        }
        left++;
        printf("  第 %2d 轮: ", pass);
        printArray(a, n);
        if (!swapped) break;
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 5. 快速排序
int partition(int a[], int low, int high, SortStat *stat) {
    int pivot = a[low];
    stat->moveCount++;
    while (low < high) {
        while (low < high) {
            stat->cmpCount++;
            if (a[high] >= pivot) {
                high--;
            } else {
                break;
            }
        }
        a[low] = a[high];
        stat->moveCount++;
        while (low < high) {
            stat->cmpCount++;
            if (a[low] <= pivot) {
                low++;
            } else {
                break;
            }
        }
        a[high] = a[low];
        stat->moveCount++;
    }
    a[low] = pivot;
    stat->moveCount++;
    return low;
}
 
void quickSortRec(int a[], int low, int high, int n, SortStat *stat, int *step) {
    if (low < high) {
        int p = partition(a, low, high, stat);
        (*step)++;
        if (*step <= 4) {
            printf("  划分 %d (枢轴=%2d): ", *step, a[p]);
            printArray(a, n);
        }
        quickSortRec(a, low, p - 1, n, stat, step);
        quickSortRec(a, p + 1, high, n, stat, step);
    }
}
 
void quickSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    int step = 0;
    printf("\n【5. 快速排序】\n");
    quickSortRec(a, 0, n - 1, n, stat, &step);
    printf("  最终结果: ");
    printArray(a, n);
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 6. 堆排序（大顶堆）
void heapAdjust(int a[], int root, int heapSize, SortStat *stat) {
    int temp = a[root];
    stat->moveCount++;
    int child = 2 * root + 1;
    while (child < heapSize) {
        if (child + 1 < heapSize) {
            stat->cmpCount++;
            if (a[child + 1] > a[child]) {
                child++;
            }
        }
        stat->cmpCount++;
        if (temp >= a[child]) break;
        a[root] = a[child];
        stat->moveCount++;
        root = child;
        child = 2 * root + 1;
    }
    a[root] = temp;
    stat->moveCount++;
}
 
void heapSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    printf("\n【6. 堆排序】\n");
    // 建立初始大顶堆
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapAdjust(a, i, n, stat);
    }
    printf("  初建大顶堆: ");
    printArray(a, n);
    // 依次将堆顶最大值交换至末尾并调整剩余堆
    for (int i = n - 1; i > 0; i--) {
        int tmp = a[0];
        a[0] = a[i];
        a[i] = tmp;
        stat->moveCount += 3;
        heapAdjust(a, 0, i, stat);
        if (i >= n - 2 || i == 1) {
            printf("  第 %2d 趟:   ", n - i);
            printArray(a, n);
        } else if (i == n - 3) {
            printf("  ... (中间趟次略) ...\n");
        }
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 7. 二路归并排序
void merge(int a[], int tmp[], int left, int mid, int right, SortStat *stat) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        stat->cmpCount++;
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
        stat->moveCount++;
    }
    while (i <= mid) {
        tmp[k++] = a[i++];
        stat->moveCount++;
    }
    while (j <= right) {
        tmp[k++] = a[j++];
        stat->moveCount++;
    }
    for (i = left; i <= right; i++) {
        a[i] = tmp[i];
        stat->moveCount++;
    }
}
 
void mergeSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;
    stat->moveCount = 0;
    int tmp[N];
    printf("\n【7. 二路归并排序】\n");
    int pass = 0;
    for (int width = 1; width < n; width *= 2) {
        pass++;
        for (int left = 0; left < n; left += 2 * width) {
            int mid = left + width - 1;
            int right = left + 2 * width - 1;
            if (mid >= n - 1) continue;
            if (right >= n) right = n - 1;
            merge(a, tmp, left, mid, right, stat);
        }
        printf("  第 %2d 趟(步长=%d): ", pass, width);
        printArray(a, n);
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
// 8. 基数排序（LSD：按个位、十位两趟分配收集）
void radixSort(int a[], int n, SortStat *stat) {
    stat->cmpCount = 0;   // 基数排序为非比较类排序
    stat->moveCount = 0;
    int output[N];
    printf("\n【8. 基数排序】\n");
    for (int exp = 1, pass = 1; exp <= 10; exp *= 10, pass++) {
        int count[10] = {0};
        for (int i = 0; i < n; i++) {
            count[(a[i] / exp) % 10]++;
        }
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            int d = (a[i] / exp) % 10;
            output[count[d] - 1] = a[i];
            count[d]--;
            stat->moveCount++;
        }
        for (int i = 0; i < n; i++) {
            a[i] = output[i];
            stat->moveCount++;
        }
        printf("  第 %d 趟(按%s位): ", pass, exp == 1 ? "个" : "十");
        printArray(a, n);
    }
    printf("  比较次数: %d, 移动次数: %d\n", stat->cmpCount, stat->moveCount);
}
 
int main() {
    int orig[N], work[N];
    srand(20261130); // 使用固定种子便于复现，实际可用 (unsigned)time(NULL)
    for (int i = 0; i < N; i++) {
        orig[i] = rand() % 90 + 10; // 生成 10~99 的 2 位正整数
    }
 
    printf("随机生成的 16 个 2 位正整数: ");
    printArray(orig, N);
 
    SortStat stats[8] = {
        {"直接插入排序", 0, 0},
        {"简单选择排序", 0, 0},
        {"冒泡排序    ", 0, 0},
        {"双向冒泡排序", 0, 0},
        {"快速排序    ", 0, 0},
        {"堆排序      ", 0, 0},
        {"二路归并排序", 0, 0},
        {"基数排序    ", 0, 0}
    };
 
    copyArray(orig, work, N); insertionSort(work, N, &stats[0]);
    copyArray(orig, work, N); selectionSort(work, N, &stats[1]);
    copyArray(orig, work, N); bubbleSort(work, N, &stats[2]);
    copyArray(orig, work, N); cocktailSort(work, N, &stats[3]);
    copyArray(orig, work, N); quickSort(work, N, &stats[4]);
    copyArray(orig, work, N); heapSort(work, N, &stats[5]);
    copyArray(orig, work, N); mergeSort(work, N, &stats[6]);
    copyArray(orig, work, N); radixSort(work, N, &stats[7]);
 
    printf("\n========== 8 种排序算法性能统计汇总 ==========\n");
    printf("排序算法        关键字比较次数   记录移动次数\n");
    printf("----------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        printf("%s        %-14d   %d\n", stats[i].name, stats[i].cmpCount, stats[i].moveCount);
    }
    printf("----------------------------------------------\n");
    return 0;
}
