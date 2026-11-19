#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CHARS 128
#define MAX_TEXT_LEN 1024
#define MAX_BITS_LEN 8192

// 哈夫曼树结点结构（静态三叉链表）
typedef struct {
    char ch;
    int weight;
    int parent, lchild, rchild;
} HTNode;

// 统计不同字符个数及出现频率
int countCharFreq(const char *text, char chars[], int freqs[]) {
    int table[256] = {0};
    for (int i = 0; text[i] != '\0'; i++) {
        unsigned char c = (unsigned char)text[i];
        table[c]++;
    }
    int n = 0;
    for (int c = 0; c < 256; c++) {
        if (table[c] > 0) {
            chars[n] = (char)c;
            freqs[n] = table[c];
            n++;
        }
    }
    return n;
}

// 在 HT[1..range] 中选择 parent 为 0 且权值最小的两个结点 s1 和 s2
void selectTwoMin(HTNode HT[], int range, int *s1, int *s2) {
    int min1 = 0x7fffffff, min2 = 0x7fffffff;
    *s1 = *s2 = 0;
    for (int i = 1; i <= range; i++) {
        if (HT[i].parent == 0) {
            if (HT[i].weight < min1) {
                min2 = min1;
                *s2 = *s1;
                min1 = HT[i].weight;
                *s1 = i;
            } else if (HT[i].weight < min2) {
                min2 = HT[i].weight;
                *s2 = i;
            }
        }
    }
}

// 构造哈夫曼树并求每个字符的哈夫曼编码
void buildHuffmanTreeAndCodes(HTNode HT[], char *HC[], char chars[], int freqs[], int n) {
    int m = 2 * n - 1;
    for (int i = 1; i <= n; i++) {
        HT[i].ch = chars[i - 1];
        HT[i].weight = freqs[i - 1];
        HT[i].parent = HT[i].lchild = HT[i].rchild = 0;
    }
    for (int i = n + 1; i <= m; i++) {
        HT[i].ch = '\0';
        HT[i].weight = 0;
        HT[i].parent = HT[i].lchild = HT[i].rchild = 0;
    }
    // 构造非叶子结点
    for (int i = n + 1; i <= m; i++) {
        int s1, s2;
        selectTwoMin(HT, i - 1, &s1, &s2);
        HT[s1].parent = i;
        HT[s2].parent = i;
        HT[i].lchild = s1;
        HT[i].rchild = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
    // 从叶子到根逆向求每个字符的哈夫曼编码
    char *cd = (char *)malloc(n * sizeof(char));
    cd[n - 1] = '\0';
    for (int i = 1; i <= n; i++) {
        int start = n - 1;
        for (int c = i, f = HT[i].parent; f != 0; c = f, f = HT[f].parent) {
            if (HT[f].lchild == c) {
                cd[--start] = '0';
            } else {
                cd[--start] = '1';
            }
        }
        HC[i] = (char *)malloc((n - start) * sizeof(char));
        strcpy(HC[i], &cd[start]);
    }
    free(cd);
}

// 将英文原文压缩为哈夫曼 0/1 比特流字符串
void compressText(const char *text, HTNode HT[], char *HC[], int n, char *encodedBits) {
    encodedBits[0] = '\0';
    for (int i = 0; text[i] != '\0'; i++) {
        for (int j = 1; j <= n; j++) {
            if (HT[j].ch == text[i]) {
                strcat(encodedBits, HC[j]);
                break;
            }
        }
    }
}

// 将哈夫曼 0/1 比特流解压还原为原文（从根结点向下译码）
void decompressText(const char *encodedBits, HTNode HT[], int n, char *decodedText) {
    int m = 2 * n - 1;
    int p = m; // 从根结点 m 开始
    int outIdx = 0;
    for (int i = 0; encodedBits[i] != '\0'; i++) {
        if (encodedBits[i] == '0') {
            p = HT[p].lchild;
        } else {
            p = HT[p].rchild;
        }
        // 到达叶子结点
        if (HT[p].lchild == 0 && HT[p].rchild == 0) {
            decodedText[outIdx++] = HT[p].ch;
            p = m; // 重置回根结点继续译码下一个字符
        }
    }
    decodedText[outIdx] = '\0';
}

int main(void) {
    const char *text =
        "The Chinese official said he viewed the Trump Presidency not as an aberration "
        "but as the product of a failing political system. This jibes with other accounts. "
        "The Chinese leadership believes that the United States, and Western democracies in general, "
        "haven't risen to the challenge of a globalized economy, which necessitates big changes in "
        "production patterns, as well as major upgrades in education and public infrastructure. "
        "In Trump and Trumpism, the Chinese see an inevitable backlash to this failure.";

    int totalLen = (int)strlen(text);
    char chars[MAX_CHARS];
    int freqs[MAX_CHARS];
    int n = countCharFreq(text, chars, freqs);

    HTNode HT[2 * MAX_CHARS];
    char *HC[MAX_CHARS];
    buildHuffmanTreeAndCodes(HT, HC, chars, freqs, n);

    printf("【① 英文原文、不同字符个数、出现频率及哈夫曼编码】\n");
    printf("英文原文（总长度 %d 字符）：\n%s\n\n", totalLen, text);
    printf("不同字符个数：%d 种\n", n);
    printf("各字符出现频次、频率及哈夫曼编码表：\n");
    printf("------------------------------------------------------------------------\n");
    printf("序号  字符    频次  频率(%%)   哈夫曼编码        | 序号  字符    频次  频率(%%)   哈夫曼编码\n");
    printf("------------------------------------------------------------------------\n");
    int half = (n + 1) / 2;
    for (int i = 1; i <= half; i++) {
        char disp1[8];
        if (HT[i].ch == ' ') strcpy(disp1, "' '");
        else snprintf(disp1, sizeof(disp1), "'%c'", HT[i].ch);
        printf("%2d    %-5s  %3d   %5.2f%%    %-15s",
               i, disp1, HT[i].weight, (HT[i].weight * 100.0) / totalLen, HC[i]);

        int j = i + half;
        if (j <= n) {
            char disp2[8];
            if (HT[j].ch == ' ') strcpy(disp2, "' '");
            else snprintf(disp2, sizeof(disp2), "'%c'", HT[j].ch);
            printf(" | %2d    %-5s  %3d   %5.2f%%    %-15s",
                   j, disp2, HT[j].weight, (HT[j].weight * 100.0) / totalLen, HC[j]);
        }
        printf("\n");
    }
    printf("------------------------------------------------------------------------\n");

    char encodedBits[MAX_BITS_LEN];
    compressText(text, HT, HC, n, encodedBits);
    int bitLen = (int)strlen(encodedBits);
    printf("\n【② 该段英文的哈夫曼压缩编码（共 %d bits，原始 ASCII 需 %d bits，压缩率 %.2f%%）】\n",
           bitLen, totalLen * 8, (bitLen * 100.0) / (totalLen * 8));
    for (int i = 0; i < bitLen; i++) {
        putchar(encodedBits[i]);
        if ((i + 1) % 100 == 0) putchar('\n');
    }
    if (bitLen % 100 != 0) putchar('\n');

    char decodedText[MAX_TEXT_LEN];
    decompressText(encodedBits, HT, n, decodedText);
    printf("\n【③ 该段英文解压后的文字】\n%s\n", decodedText);

    bool isLossless = (strcmp(text, decodedText) == 0);
    printf("\n【④ 无损压缩与解压检测结果】\n");
    printf("原文与解压后文字比对结果：%s（%s）\n",
           isLossless ? "完全一致" : "不一致",
           isLossless ? "成功实现无损压缩和解压！" : "压缩或解压存在误差！");

    for (int i = 1; i <= n; i++) free(HC[i]);
    return 0;
}
