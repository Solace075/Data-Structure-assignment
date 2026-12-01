#include <stdio.h>
#include <stdlib.h>
#include <time.h>
 
#define N 16
 
// 随机生成 16 个不重复的小写字母 ('a'~'z')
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
 
// 顺序查找：找到返回 1-based 位置序号，未找到返回 -1
int sequentialSearch(const char arr[], int n, char target, int *cmpCount) {
    *cmpCount = 0;
    for (int i = 0; i < n; i++) {
        (*cmpCount)++;
        if (arr[i] == target) {
            return i + 1; // 返回位置序号（从 1 开始）
        }
    }
    return -1;
}
 
int main() {
    char arr[N];
    srand(20261130);
    generateUniqueLetters(arr, N);
 
    printf("【步骤 1】随机生成的 16 个不重复字母序列：\n");
    printf("  序号: ");
    for (int i = 0; i < N; i++) printf("%2d ", i + 1);
    printf("\n  字母: ");
    for (int i = 0; i < N; i++) printf(" %c ", arr[i]);
    printf("\n\n");
 
    char target;
    int cmpCount = 0;
 
    // 分别测试查找成功与查找失败
    for (int t = 1; t <= 2; t++) {
        printf("【测试 %d】请输入待查找的字母: ", t);
        scanf(" %c", &target);
        int pos = sequentialSearch(arr, N, target, &cmpCount);
        if (pos != -1) {
            printf("  查找结果: 成功！字母 '%c' 位于第 %d 位，比较次数: %d\n\n",
                   target, pos, cmpCount);
        } else {
            printf("  查找结果: 失败！序列中不存在字母 '%c'，比较次数: %d\n\n",
                   target, cmpCount);
        }
    }
    return 0;
}
