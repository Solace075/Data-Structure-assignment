#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_CAPACITY 8

// ============================================================================
// 1. 数据结构定义
// ============================================================================

// 单个航班记录结构体（包含题目要求的全部 8 项字段）
typedef struct {
    char flightNo[12];   // 航班号，如 CA1544
    char origin[16];     // 起点站，如 合肥
    char dest[16];       // 终点站，如 北京
    char schedule[24];   // 航班期（星期），如 1,2,4,5
    char depTime[8];     // 起飞时间（4位24小时制），如 1055
    char arrTime[8];     // 到达时间（4位24小时制），如 1240
    char aircraft[12];   // 机型，如 733
    int  price;          // 票价（元），如 960
} Flight;

// 动态顺序表结构体
typedef struct {
    Flight *data;        // 指向堆区动态分配的航班数组
    int length;          // 当前实际航班条数
    int capacity;        // 当前已分配的最大容量
} FlightList;

// ============================================================================
// 2. 动态内存管理与辅助函数
// ============================================================================

// 清空输入缓冲区残留字符，防止非数字输入导致死循环
static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // 丢弃无效字符
    }
}

// 打印表头
static void printHeader(void) {
    printf("\n------------------------------------------------------------------------------------------\n");
    printf("%-10s %-8s %-8s %-18s %-10s %-10s %-8s %-8s\n",
           "航班号", "起点站", "终点站", "航班期(星期)", "起飞时间", "到达时间", "机型", "票价(元)");
    printf("------------------------------------------------------------------------------------------\n");
}

// 打印单条航班记录
static void printFlight(const Flight *f) {
    printf("%-10s %-8s %-8s %-18s %-10s %-10s %-8s %-8d\n",
           f->flightNo, f->origin, f->dest, f->schedule,
           f->depTime, f->arrTime, f->aircraft, f->price);
}

// 直接插入排序：按航班号字典序升序排列（为二分查找提供有序前提）
void sortByFlightNo(FlightList *list) {
    for (int i = 1; i < list->length; ++i) {
        Flight key = list->data[i];
        int j = i - 1;
        while (j >= 0 && strcmp(list->data[j].flightNo, key.flightNo) > 0) {
            list->data[j + 1] = list->data[j];
            --j;
        }
        list->data[j + 1] = key;
    }
}

// 动态扩容：当 length == capacity 时，用 realloc 将容量扩大为原来的 2 倍
static int expandCapacity(FlightList *list) {
    int newCap = (list->capacity > 0) ? (list->capacity * 2) : INIT_CAPACITY;
    Flight *newData = (Flight *)realloc(list->data, sizeof(Flight) * (size_t)newCap);
    if (newData == NULL) {
        printf("  [错误] 动态扩容失败，内存不足！\n");
        return 0;
    }
    list->data = newData;
    list->capacity = newCap;
    printf("  [系统] 动态顺序表已自动扩容：容量 -> %d\n", list->capacity);
    return 1;
}

// 初始化动态顺序表：malloc 申请堆内存，载入 8 条预设航班并排序
void initFlights(FlightList *list) {
    list->data = (Flight *)malloc(sizeof(Flight) * INIT_CAPACITY);
    if (list->data == NULL) {
        printf("  [错误] 初始内存分配失败！\n");
        exit(1);
    }
    list->length = 0;
    list->capacity = INIT_CAPACITY;

    const Flight presets[] = {
        {"CA1544", "合肥", "北京", "1,2,4,5",       "1055", "1240", "733", 960},
        {"MU5341", "上海", "广州", "1,2,3,4,5,6,7", "1420", "1615", "M90", 1280},
        {"CZ3869", "重庆", "深圳", "2,4,6",         "0855", "1035", "733", 1010},
        {"MU3682", "桂林", "南京", "2,3,4,6,7",     "2050", "2215", "M90", 1380},
        {"HU1836", "上海", "北京", "1,2,3,4,5,6,7", "0940", "1120", "738", 1250},
        {"CZ3528", "成都", "厦门", "1,3,4,5,7",     "1510", "1650", "CRJ", 1060},
        {"MU4596", "昆明", "西安", "1,3,5,6",       "1015", "1140", "328", 1160},
        {"SC7425", "青岛", "海口", "1,3,6",         "1920", "2120", "DH4", 1630}
    };

    int n = (int)(sizeof(presets) / sizeof(presets[0]));
    for (int i = 0; i < n; ++i) {
        if (list->length == list->capacity && !expandCapacity(list)) {
            break;
        }
        list->data[list->length++] = presets[i];
    }
    sortByFlightNo(list);
}

// 销毁动态顺序表：释放堆内存并置空指针，防止悬空指针与内存泄漏
void destroyFlights(FlightList *list) {
    free(list->data);
    list->data = NULL;
    list->length = 0;
    list->capacity = 0;
}

// ============================================================================
// 3. 核心查询与增删维护算法
// ============================================================================

// 算法 1：折半查找（二分查找）——按航班号精准检索，时间复杂度 O(log N)
int binarySearchByFlightNo(const FlightList *list, const char *targetNo) {
    int low = 0;
    int high = list->length - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2; // 防止整数溢出
        int cmp = strcmp(list->data[mid].flightNo, targetNo);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// 功能 1：按航班号查询
void queryByFlightNo(const FlightList *list) {
    char target[12];
    printf("\n请输入要查询的航班号（如 CA1544）: ");
    scanf("%11s", target);

    int idx = binarySearchByFlightNo(list, target);
    if (idx == -1) {
        printf("  [结果] 未找到航班号为 %s 的航班。\n", target);
    } else {
        printf("  [结果] 二分查找命中（下标 %d）：", idx);
        printHeader();
        printFlight(&list->data[idx]);
        printf("------------------------------------------------------------------------------------------\n");
    }
}

// 功能 2~6：通用顺序检索（mode: 2起点站 / 3终点站 / 4航班期 / 5起飞时间 / 6到达时间）
void queryByField(const FlightList *list, int mode) {
    char keyword[24];
    const char *prompts[] = {
        "", "",
        "请输入起点站（如 上海）: ",
        "请输入终点站（如 北京）: ",
        "请输入航班期星期数字（1~7，如 2）: ",
        "请输入起飞时间（4位数字，如 0940）: ",
        "请输入到达时间（4位数字，如 1120）: "
    };

    printf("\n%s", prompts[mode]);
    scanf("%23s", keyword);

    int found = 0;
    for (int i = 0; i < list->length; ++i) {
        const Flight *f = &list->data[i];
        int match = 0;

        if (mode == 2 && strcmp(f->origin, keyword) == 0) {
            match = 1;
        } else if (mode == 3 && strcmp(f->dest, keyword) == 0) {
            match = 1;
        } else if (mode == 4 && strlen(keyword) == 1 &&
                   keyword[0] >= '1' && keyword[0] <= '7' &&
                   strchr(f->schedule, keyword[0]) != NULL) {
            match = 1;
        } else if (mode == 5 && strcmp(f->depTime, keyword) == 0) {
            match = 1;
        } else if (mode == 6 && strcmp(f->arrTime, keyword) == 0) {
            match = 1;
        }

        if (match) {
            if (found == 0) {
                printHeader();
            }
            printFlight(f);
            ++found;
        }
    }

    if (found == 0) {
        printf("  [结果] 未找到符合条件（%s）的航班。\n", keyword);
    } else {
        printf("------------------------------------------------------------------------------------------\n");
        printf("  [结果] 共找到 %d 条符合条件的航班记录。\n", found);
    }
}

// 功能 7：显示全部航班信息
void displayAllFlights(const FlightList *list) {
    printf("\n【全部航班信息表（共 %d 条 / 当前容量 %d）】", list->length, list->capacity);
    printHeader();
    for (int i = 0; i < list->length; ++i) {
        printFlight(&list->data[i]);
    }
    printf("------------------------------------------------------------------------------------------\n");
}

// 功能 8：新增航班（演示 realloc 自动扩容 + 重新维持有序）
void addFlight(FlightList *list) {
    Flight f;
    memset(&f, 0, sizeof(Flight));

    printf("\n【新增航班信息】\n");
    printf("  请输入航班号（如 ZH9801）: ");
    scanf("%11s", f.flightNo);

    if (binarySearchByFlightNo(list, f.flightNo) != -1) {
        printf("  [提示] 航班号 %s 已存在，无法重复添加！\n", f.flightNo);
        return;
    }

    printf("  请输入起点站: ");
    scanf("%15s", f.origin);
    printf("  请输入终点站: ");
    scanf("%15s", f.dest);
    printf("  请输入航班期（如 1,3,5）: ");
    scanf("%23s", f.schedule);
    printf("  请输入起飞时间（如 0830）: ");
    scanf("%7s", f.depTime);
    printf("  请输入到达时间（如 1045）: ");
    scanf("%7s", f.arrTime);
    printf("  请输入机型（如 738）: ");
    scanf("%11s", f.aircraft);
    printf("  请输入票价（整数元）: ");
    while (scanf("%d", &f.price) != 1 || f.price < 0) {
        printf("  [错误] 票价必须是非负整数，请重新输入: ");
        clearInputBuffer();
    }

    if (list->length == list->capacity && !expandCapacity(list)) {
        return;
    }
    list->data[list->length++] = f;
    sortByFlightNo(list);
    printf("  [成功] 航班 %s 添加成功！当前总数：%d / 容量：%d\n",
           f.flightNo, list->length, list->capacity);
}

// ============================================================================
// 4. 主控查询菜单与程序入口
// ============================================================================

static void showMenu(void) {
    printf("\n=============================================\n");
    printf("   飞机航班信息查询与检索系统 \n");
    printf("=============================================\n");
    printf("  1. 按航班号查询（二分查找 O(log N)）\n");
    printf("  2. 按起点站查询（顺序查找 O(N)）\n");
    printf("  3. 按终点站查询（顺序查找 O(N)）\n");
    printf("  4. 按航班期查询（星期 1~7 匹配）\n");
    printf("  5. 按起飞时间查询（如 0940）\n");
    printf("  6. 按到达时间查询（如 1120）\n");
    printf("  7. 显示全部航班信息\n");
    printf("  8. 新增航班信息（自动 realloc 扩容）\n");
    printf("  0. 退出系统（自动 free 释放内存）\n");
    printf("=============================================\n");
    printf("请选择菜单项 (0-8): ");
}

int main(void) {
    FlightList list;
    initFlights(&list);

    int choice = -1;
    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            printf("  [错误] 请输入 0~8 之间的数字！\n");
            clearInputBuffer();
            continue;
        }

        if (choice == 0) {
            destroyFlights(&list);
            printf("\n堆内存已安全释放，感谢使用飞机航班信息查询系统，再见！\n");
            break;
        } else if (choice == 1) {
            queryByFlightNo(&list);
        } else if (choice >= 2 && choice <= 6) {
            queryByField(&list, choice);
        } else if (choice == 7) {
            displayAllFlights(&list);
        } else if (choice == 8) {
            addFlight(&list);
        } else {
            printf("  [错误] 无效菜单项，请重新选择。\n");
        }
    }
    return 0;
}