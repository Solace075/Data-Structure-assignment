#include <stdio.h>
#include <stdbool.h>
 
#define MAX_VEX 7
#define INF 99999
 
// 图的邻接矩阵存储结构
typedef struct {
    int vexs[MAX_VEX];
    int arcs[MAX_VEX][MAX_VEX];
    int vexNum, edgeNum;
} MGraph;
 
// 建立给定无向带权图的邻接矩阵
void createMGraph(MGraph *G) {
    int edges[][3] = {
        {0, 1, 28}, {0, 5, 10}, {1, 2, 16},
        {1, 6, 14}, {2, 3, 12}, {3, 4, 22},
        {3, 6, 18}, {4, 5, 25}, {4, 6, 24}
    };
    int edgeCount = sizeof(edges) / sizeof(edges[0]);
    G->vexNum = MAX_VEX;
    G->edgeNum = edgeCount;
    for (int i = 0; i < G->vexNum; i++) {
        G->vexs[i] = i;
        for (int j = 0; j < G->vexNum; j++) {
            G->arcs[i][j] = (i == j) ? 0 : INF;
        }
    }
    for (int k = 0; k < edgeCount; k++) {
        int u = edges[k][0], v = edges[k][1], w = edges[k][2];
        G->arcs[u][v] = w;
        G->arcs[v][u] = w;
    }
}
 
// 利用普里姆（Prim）算法求最小生成树（从顶点 start 出发）
void miniSpanTreePrim(const MGraph *G, int start) {
    int lowcost[MAX_VEX];   // 记录生成树集合 U 到各未加入顶点的最小边权值（0 表示已加入 U）
    int adjvex[MAX_VEX];    // 记录 lowcost[i] 对应的集合 U 中的依附顶点下标
    int totalWeight = 0;    // 累加最小生成树的总权值
 
    // 1. 初始化：将起点 start 加入生成树集合 U
    for (int i = 0; i < G->vexNum; i++) {
        lowcost[i] = G->arcs[start][i]; // 初始代价为 start 到各顶点的边权
        adjvex[i] = start;              // 初始依附顶点均为 start
    }
    lowcost[start] = 0;                 // 标记起点已加入集合 U
 
    printf("【步骤1】Prim 算法（从顶点 %d 出发）构造最小生成树的选边过程：\n", start);
    printf("--------------------------------------------------\n");
    printf("  序号      选中边          边权值\n");
    printf("--------------------------------------------------\n");
 
    // 2. 循环 n-1 次，每次选出一条连接 U 与 V-U 的最小权值边
    for (int step = 1; step < G->vexNum; step++) {
        int minWeight = INF;
        int k = -1;                     // 记录本轮选出的新顶点下标
 
        // 在所有尚未加入集合 U 的顶点中，寻找 lowcost 最小的顶点 k
        for (int j = 0; j < G->vexNum; j++) {
            if (lowcost[j] != 0 && lowcost[j] < minWeight) {
                minWeight = lowcost[j];
                k = j;
            }
        }
 
        // 输出选中的最小生成树边并累加总权值
        printf("  第 %d 条    (%d, %d)           %d\n", step, adjvex[k], k, minWeight);
        totalWeight += minWeight;
        lowcost[k] = 0;                 // 将顶点 k 正式并入集合 U
 
        // 3. 以新并入的顶点 k 为跳板，更新其余未加入顶点的最小代价及依附顶点
        for (int j = 0; j < G->vexNum; j++) {
            if (lowcost[j] != 0 && G->arcs[k][j] < lowcost[j]) {
                lowcost[j] = G->arcs[k][j]; // 更新最小边权
                adjvex[j] = k;              // 同步更新依附顶点为 k
            }
        }
    }
    printf("--------------------------------------------------\n");
    printf("【步骤2】最小生成树总权值：%d\n", totalWeight);
}
 
int main() {
    MGraph G;
    createMGraph(&G);
    miniSpanTreePrim(&G, 0);
    return 0;
}
