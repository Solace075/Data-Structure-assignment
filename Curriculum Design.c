/**
 * ============================================================================
 * 数据结构课程设计：学生成绩管理系统（纯 C 语言 · 哈希链表 + 归并稳定排序）
 * ============================================================================
 * 核心数据结构：哈希表（多项式滚动哈希 + 除留余数法）+ 链地址法（单链表解决冲突）
 * 核心算法：
 *   1. O(1) 平均时间复杂度的学号查重、查询与成绩修改
 *   2. O(N) 遍历哈希表的按姓名查询（支持同名学生全部输出）
 *   3. O(N log N) 手写归并排序（稳定排序）+ 标准竞赛并列名次计算
 * 编译命令：gcc -std=c11 -O2 -Wall -Wextra student_grade_system.c -o student_grade_system -lm
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* 哈希表桶数量：选取质数 13，减少聚集冲突并便于演示拉链效果 */
#define TABLE_SIZE 13
#define ID_LEN     24
#define NAME_LEN   32
#define GENDER_LEN 8

/* ============================================================================
 * 1. 数据结构定义
 * ============================================================================ */

/* 学生信息结构体（包含题目要求的全部 9 项字段） */
typedef struct Student {
    char id[ID_LEN];           /* 学号（唯一主键，用于哈希计算） */
    char name[NAME_LEN];       /* 姓名 */
    char gender[GENDER_LEN];   /* 性别 */
    double english;            /* 英语成绩 [0, 100] */
    double math;               /* 数学成绩 [0, 100] */
    double programming;        /* 程序设计成绩 [0, 100] */
    double dataStructure;      /* 数据结构成绩 [0, 100] */
    double total;              /* 总分（自动计算） */
    int rank;                  /* 名次（0 表示尚未排序，支持并列名次） */
} Student;

/* 哈希链表结点（链地址法单链表结点） */
typedef struct StudentNode {
    Student data;
    struct StudentNode *next;
} StudentNode;

/* 哈希链表成绩管理系统结构体 */
typedef struct HashGradeSystem {
    StudentNode *buckets[TABLE_SIZE]; /* 哈希桶指针数组 */
    int count;                        /* 当前学生总数 */
    int isRankValid;                  /* 名次有效标志（1 有效，0 需重新排序） */
} HashGradeSystem;

/* ============================================================================
 * 2. 内部辅助函数
 * ============================================================================ */

/* 清空标准输入缓冲区残留字符，防止非数字输入导致死循环 */
static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* 丢弃残留字符 */
    }
}

/* 初始化哈希链表系统 */
void initSystem(HashGradeSystem *sys) {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        sys->buckets[i] = NULL;
    }
    sys->count = 0;
    sys->isRankValid = 0;
}

/* 销毁系统：遍历所有哈希桶，逐结点 free 释放堆内存，防止内存泄漏 */
void destroySystem(HashGradeSystem *sys) {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        StudentNode *curr = sys->buckets[i];
        while (curr != NULL) {
            StudentNode *toDelete = curr;
            curr = curr->next;
            free(toDelete);
        }
        sys->buckets[i] = NULL;
    }
    sys->count = 0;
    sys->isRankValid = 0;
}

/* 哈希函数：多项式滚动哈希（BKDRHash 思想，基数 131）+ 除留余数法 */
int hashFunc(const char *id) {
    unsigned long long hashVal = 0;
    while (*id != '\0') {
        hashVal = hashVal * 131ULL + (unsigned char)(*id);
        ++id;
    }
    return (int)(hashVal % TABLE_SIZE);
}

/* 按学号查找结点指针（平均 O(1)，最坏 O(N)） */
StudentNode *findNodeById(const HashGradeSystem *sys, const char *id) {
    int index = hashFunc(id);
    StudentNode *curr = sys->buckets[index];
    while (curr != NULL) {
        if (strcmp(curr->data.id, id) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/* 安全读取单科成绩（校验数字格式与 [0, 100] 合法区间） */
static double inputValidScore(const char *subjectName) {
    double score = 0.0;
    while (1) {
        printf("  请输入%s成绩 (0~100): ", subjectName);
        if (scanf("%lf", &score) != 1) {
            printf("  [错误] 输入无效，请输入数字！\n");
            clearInputBuffer();
            continue;
        }
        if (score < 0.0 || score > 100.0) {
            printf("  [错误] 成绩必须在 0 到 100 之间，请重新输入！\n");
            continue;
        }
        return score;
    }
}

/* 打印学生信息表头 */
static void printTableHeader(void) {
    printf("\n-----------------------------------------------------------------------------------------------\n");
    printf("%-12s %-10s %-6s %-8s %-8s %-10s %-10s %-8s %-8s\n",
           "学号", "姓名", "性别", "英语", "数学", "程序设计", "数据结构", "总分", "名次");
    printf("-----------------------------------------------------------------------------------------------\n");
}

/* 打印单条学生记录 */
static void printStudentRow(const Student *s, int isRankValid) {
    printf("%-12s %-10s %-6s %-8.1f %-8.1f %-10.1f %-10.1f %-8.1f ",
           s->id, s->name, s->gender,
           s->english, s->math, s->programming, s->dataStructure, s->total);
    if (s->rank > 0 && isRankValid) {
        printf("%-8d\n", s->rank);
    } else {
        printf("%-8s\n", "未排序");
    }
}

/* 归并排序 - 合并步骤（核心：使用 >= 保证同分元素相对次序不变，实现稳定排序） */
static void merge(StudentNode **arr, StudentNode **temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i]->data.total >= arr[j]->data.total) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }
    for (int p = left; p <= right; ++p) {
        arr[p] = temp[p];
    }
}

/* 归并排序 - 分治递归步骤（时间复杂度恒为 O(N log N)） */
static void mergeSort(StudentNode **arr, StudentNode **temp, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2; /* 防止 (left + right) 整数溢出 */
    mergeSort(arr, temp, left, mid);
    mergeSort(arr, temp, mid + 1, right);
    merge(arr, temp, left, mid, right);
}

/* 内部直接插入接口（供交互录入与演示数据初始化复用） */
int insertStudentDirect(HashGradeSystem *sys, const Student *rawStu) {
    /* 1. 学号查重 */
    if (findNodeById(sys, rawStu->id) != NULL) {
        return 0;
    }
    /* 2. 成绩范围校验 */
    if (rawStu->english < 0.0 || rawStu->english > 100.0 ||
        rawStu->math < 0.0 || rawStu->math > 100.0 ||
        rawStu->programming < 0.0 || rawStu->programming > 100.0 ||
        rawStu->dataStructure < 0.0 || rawStu->dataStructure > 100.0) {
        return 0;
    }

    StudentNode *newNode = (StudentNode *)malloc(sizeof(StudentNode));
    if (newNode == NULL) {
        printf("  [错误] 内存分配失败！\n");
        return 0;
    }

    newNode->data = *rawStu;
    newNode->data.total = rawStu->english + rawStu->math
                        + rawStu->programming + rawStu->dataStructure;
    newNode->data.rank = 0;
    newNode->next = NULL;

    int index = hashFunc(newNode->data.id);

    /* 尾插法挂载到对应哈希桶链表末尾，保留同桶录入顺序 */
    if (sys->buckets[index] == NULL) {
        sys->buckets[index] = newNode;
    } else {
        StudentNode *curr = sys->buckets[index];
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = newNode;
    }

    sys->count++;
    sys->isRankValid = 0;
    return 1;
}

/* ============================================================================
 * 3. 六大核心业务功能模块
 * ============================================================================ */

/* 功能 1：学生信息的录入（查重 + 成绩上限校验 + 自动计算总分） */
void addStudent(HashGradeSystem *sys) {
    Student stu;
    memset(&stu, 0, sizeof(Student));

    printf("\n【功能 1：学生信息录入】\n");
    printf("  请输入学号: ");
    scanf("%23s", stu.id);

    if (findNodeById(sys, stu.id) != NULL) {
        printf("  [提示] 学号 %s 已存在，禁止重复录入！\n", stu.id);
        return;
    }

    printf("  请输入姓名: ");
    scanf("%31s", stu.name);
    printf("  请输入性别 (男/女): ");
    scanf("%7s", stu.gender);

    stu.english = inputValidScore("英语");
    stu.math = inputValidScore("数学");
    stu.programming = inputValidScore("程序设计");
    stu.dataStructure = inputValidScore("数据结构");

    if (insertStudentDirect(sys, &stu)) {
        double total = stu.english + stu.math + stu.programming + stu.dataStructure;
        printf("  [成功] 学生 %s（学号：%s）录入成功！总分：%.1f（映射至哈希桶 #%d）\n",
               stu.name, stu.id, total, hashFunc(stu.id));
    }
}

/* 功能 2：学生信息的查询（按学号 O(1) 哈希查找 / 按姓名 O(N) 全表遍历） */
void queryStudent(const HashGradeSystem *sys) {
    if (sys->count == 0) {
        printf("\n  [提示] 当前系统暂无学生记录。\n");
        return;
    }

    int mode = 0;
    printf("\n【功能 2：学生信息查询】\n");
    printf("  1. 按学号查询（哈希定位，平均 O(1)）\n");
    printf("  2. 按姓名查询（全表扫描，支持同名，O(N)）\n");
    printf("  请选择查询方式 (1-2): ");
    if (scanf("%d", &mode) != 1) {
        clearInputBuffer();
        printf("  [错误] 无效选择。\n");
        return;
    }

    if (mode == 1) {
        char id[ID_LEN];
        printf("  请输入要查询的学号: ");
        scanf("%23s", id);
        StudentNode *node = findNodeById(sys, id);
        if (node == NULL) {
            printf("  [结果] 未找到学号为 %s 的学生。\n", id);
        } else {
            printTableHeader();
            printStudentRow(&node->data, sys->isRankValid);
            printf("-----------------------------------------------------------------------------------------------\n");
        }
    } else if (mode == 2) {
        char name[NAME_LEN];
        printf("  请输入要查询的姓名: ");
        scanf("%31s", name);

        int foundCount = 0;
        for (int i = 0; i < TABLE_SIZE; ++i) {
            StudentNode *curr = sys->buckets[i];
            while (curr != NULL) {
                if (strcmp(curr->data.name, name) == 0) {
                    if (foundCount == 0) {
                        printTableHeader();
                    }
                    printStudentRow(&curr->data, sys->isRankValid);
                    foundCount++;
                }
                curr = curr->next;
            }
        }
        if (foundCount == 0) {
            printf("  [结果] 未找到姓名为 %s 的学生。\n", name);
        } else {
            printf("-----------------------------------------------------------------------------------------------\n");
            printf("  [结果] 共找到 %d 条匹配记录。\n", foundCount);
        }
    } else {
        printf("  [错误] 无效的查询方式。\n");
    }
}

/* 功能 3：学生信息的修改（一律按学号对应修改，仅修改四门课程成绩） */
void modifyStudentScores(HashGradeSystem *sys) {
    if (sys->count == 0) {
        printf("\n  [提示] 当前系统暂无学生记录。\n");
        return;
    }

    char id[ID_LEN];
    printf("\n【功能 3：学生成绩修改】\n");
    printf("  请输入要修改成绩的学生学号: ");
    scanf("%23s", id);

    StudentNode *node = findNodeById(sys, id);
    if (node == NULL) {
        printf("  [结果] 未找到学号为 %s 的学生，无法修改。\n", id);
        return;
    }

    printf("  当前学生信息：%s（学号：%s，当前总分：%.1f）\n",
           node->data.name, node->data.id, node->data.total);
    printf("  请输入新的四门课程成绩（仅允许修改课程成绩）：\n");

    node->data.english = inputValidScore("英语");
    node->data.math = inputValidScore("数学");
    node->data.programming = inputValidScore("程序设计");
    node->data.dataStructure = inputValidScore("数据结构");
    node->data.total = node->data.english + node->data.math
                     + node->data.programming + node->data.dataStructure;
    sys->isRankValid = 0;

    printf("  [成功] 学号 %s 的成绩已更新！新总分：%.1f\n", id, node->data.total);
}

/* 功能 4：学生总分的排序（归并稳定排序 + 标准竞赛并列名次） */
void sortByTotalScore(HashGradeSystem *sys) {
    if (sys->count == 0) {
        printf("\n  [提示] 当前系统暂无学生记录，无需排序。\n");
        return;
    }

    StudentNode **nodes = (StudentNode **)malloc(sizeof(StudentNode *) * (size_t)sys->count);
    StudentNode **temp  = (StudentNode **)malloc(sizeof(StudentNode *) * (size_t)sys->count);
    if (nodes == NULL || temp == NULL) {
        printf("  [错误] 排序辅助内存分配失败！\n");
        free(nodes);
        free(temp);
        return;
    }

    /* 1. 从哈希链表收集全部结点指针 */
    int n = 0;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        StudentNode *curr = sys->buckets[i];
        while (curr != NULL) {
            nodes[n++] = curr;
            curr = curr->next;
        }
    }

    /* 2. 执行手写归并稳定排序（按总分降序） */
    mergeSort(nodes, temp, 0, n - 1);

    /* 3. 标准竞赛并列名次评定（如 1, 2, 2, 4） */
    const double EPS = 1e-6;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && fabs(nodes[i]->data.total - nodes[i - 1]->data.total) < EPS) {
            nodes[i]->data.rank = nodes[i - 1]->data.rank;
        } else {
            nodes[i]->data.rank = i + 1;
        }
    }
    sys->isRankValid = 1;

    /* 4. 输出排序后的学生成绩表 */
    printf("\n【功能 4：按总分稳定排序结果（支持并列名次）】");
    printTableHeader();
    for (int i = 0; i < n; ++i) {
        printStudentRow(&nodes[i]->data, sys->isRankValid);
    }
    printf("-----------------------------------------------------------------------------------------------\n");

    free(nodes);
    free(temp);
}

/* 功能 5：学生信息的输出（展示全部学生及哈希链表桶结构） */
void displayAllStudents(const HashGradeSystem *sys) {
    if (sys->count == 0) {
        printf("\n  [提示] 当前系统暂无学生记录。\n");
        return;
    }

    printf("\n【功能 5：全部学生信息输出】（共 %d 人）", sys->count);
    printTableHeader();
    for (int i = 0; i < TABLE_SIZE; ++i) {
        StudentNode *curr = sys->buckets[i];
        while (curr != NULL) {
            printStudentRow(&curr->data, sys->isRankValid);
            curr = curr->next;
        }
    }
    printf("-----------------------------------------------------------------------------------------------\n");

    printf("【哈希链表底层存储结构视图（桶数 = %d）】\n", TABLE_SIZE);
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (sys->buckets[i] != NULL) {
            printf("  桶[%2d]: ", i);
            StudentNode *curr = sys->buckets[i];
            while (curr != NULL) {
                printf("%s(%s)", curr->data.id, curr->data.name);
                if (curr->next != NULL) {
                    printf(" -> ");
                }
                curr = curr->next;
            }
            printf(" -> NULL\n");
        }
    }
}

/* 辅助功能 6：一键加载演示数据（含同名与同分测试样例） */
void loadDemoData(HashGradeSystem *sys) {
    const Student demos[] = {
        {"2025001", "林晓明", "男", 85.0, 92.0, 88.0, 95.0, 0.0, 0},
        {"2025002", "陈思雨", "女", 90.0, 88.0, 91.0, 86.0, 0.0, 0},
        {"2025003", "张伟",   "男", 88.0, 90.0, 87.0, 90.0, 0.0, 0},
        {"2025004", "王芳",   "女", 78.0, 82.0, 80.0, 84.0, 0.0, 0},
        {"2025014", "张伟",   "男", 92.0, 95.0, 94.0, 96.0, 0.0, 0},
        {"2025027", "周杰伦", "男", 80.0, 85.0, 82.0, 88.0, 0.0, 0}
    };
    int totalDemos = (int)(sizeof(demos) / sizeof(demos[0]));
    int added = 0;
    for (int i = 0; i < totalDemos; ++i) {
        if (insertStudentDirect(sys, &demos[i])) {
            added++;
        }
    }
    printf("\n  [成功] 已加载 %d 条演示数据（含同名与同分测试样例）。\n", added);
}

/* ============================================================================
 * 4. 主控菜单与程序入口
 * ============================================================================ */

static void showMenu(void) {
    printf("\n=============================================\n");
    printf("     学生成绩管理系统（纯 C 哈希链表版）     \n");
    printf("=============================================\n");
    printf("  1. 学生信息的录入\n");
    printf("  2. 学生信息的查询（按学号 / 按姓名）\n");
    printf("  3. 学生信息的修改（按学号修改四科成绩）\n");
    printf("  4. 学生总分的排序（稳定排序 + 并列名次）\n");
    printf("  5. 学生信息的输出（含哈希链表结构）\n");
    printf("  6. 加载演示数据（答辩快速演示用）\n");
    printf("  0. 退出管理系统\n");
    printf("=============================================\n");
    printf("请输入功能编号 (0-6): ");
}

int main(void) {
    HashGradeSystem sys;
    initSystem(&sys);

    int choice = -1;
    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            printf("  [错误] 请输入有效的数字选项！\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                addStudent(&sys);
                break;
            case 2:
                queryStudent(&sys);
                break;
            case 3:
                modifyStudentScores(&sys);
                break;
            case 4:
                sortByTotalScore(&sys);
                break;
            case 5:
                displayAllStudents(&sys);
                break;
            case 6:
                loadDemoData(&sys);
                break;
            case 0:
                destroySystem(&sys);
                printf("\n感谢使用学生成绩管理系统，内存已安全释放，再见！\n");
                return 0;
            default:
                printf("  [错误] 无效选项，请输入 0~6 之间的数字。\n");
                break;
        }
    }
    return 0;
}