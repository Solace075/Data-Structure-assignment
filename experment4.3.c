#include <stdio.h>
#include <stdlib.h>
#include <time.h>
 
#define N 16
 
// 随机生成 16 个不重复的小写字母
void generateUniqueLetters(char arr[], int n) {
    int used[26] = {0};
    int count = 0;
    while (count < n) {
        int idx = rand() % 26;
        if (!used[idx]) {
            used[idx] = 1;
            arr[count++] = (char)('a' + idx);
        }
    }
}
 
// 折半查找前先对数组按升序排序（直接插入排序）
void sortLetters(char arr[], int n) {
    for (int i = 1; i < n; i++) {
        char key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
 
// 折半查找：找到返回 1-based 位置序号，未找到返回 -1
int binarySearch(const char arr[], int n, char target, int *cmpCount) {
    int low = 0, high = n - 1;
    *cmpCount = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*cmpCount)++;
        printf("  第 %d 次比较: low=%2d, high=%2d, mid=%2d (arr[mid]='%c')\n",
               *cmpCount, low + 1, high + 1, mid + 1, arr[mid]);
        if (arr[mid] == target) {
            return mid + 1;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
 
int main() {
    char arr[N];
    srand(20261130);
    generateUniqueLetters(arr, N);
    sortLetters(arr, N);
 
    printf("【步骤 1】排序后的 16 个不重复字母有序表：\n");
    printf("  序号: ");
    for (int i = 0; i < N; i++) printf("%2d ", i + 1);
    printf("\n  字母: ");
    for (int i = 0; i < N; i++) printf(" %c ", arr[i]);
    printf("\n\n");
 
    char target;
    int cmpCount = 0;
    for (int t = 1; t <= 2; t++) {
        printf("【测试 %d】请输入待查找的字母: ", t);
        scanf(" %c", &target);
        int pos = binarySearch(arr, N, target, &cmpCount);
        if (pos != -1) {
            printf("  查找结果: 成功！字母 '%c' 位于有序表第 %d 位，比较次数: %d\n\n",
                   target, pos, cmpCount);
        } else {
            printf("  查找结果: 失败！有序表中不存在字母 '%c'，比较次数: %d\n\n",
                   target, cmpCount);
        }
    }
    return 0;
}
