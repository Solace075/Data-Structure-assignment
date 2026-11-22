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
 
// 递归打印从源点到顶点 v 的最短路径
void printPath(const int prev[], int v) {
    if (prev[v] == -1) {
        printf("%d", v);
        return;
    }
    printPath(prev, prev[v]);
    printf(" -> %d", v);
}
 
// 利用狄克斯特拉（Dijkstra）算法求源点 start 到其余各顶点的最短路径
void shortestPathDijkstra(const MGraph *G, int start) {
    int dist[MAX_VEX];          // dist[i] 记录源点 start 到顶点 i 的当前最短路径长度
    int prev[MAX_VEX];          // prev[i] 记录最短路径上顶点 i 的直接前驱顶点
    bool final[MAX_VEX];        // final[i] 标记顶点 i 是否已确定最终最短路径
 
    // 1. 初始化距离数组、前驱数组与确定标记数组
    for (int i = 0; i < G->vexNum; i++) {
        final[i] = false;
        dist[i] = G->arcs[start][i];
        if (dist[i] < INF && i != start) {
            prev[i] = start;    // 与源点直接相连的顶点，前驱设为 start
        } else {
            prev[i] = -1;       // 源点自身及暂不可达顶点，前驱设为 -1
        }
    }
    dist[start] = 0;
    final[start] = true;        // 源点加入已确定最短路径集合 S
 
    // 2. 主循环 n-1 次，每次确定一个距离源点最近的未确定顶点 u
    for (int step = 1; step < G->vexNum; step++) {
        int minDist = INF;
        int u = -1;
 
        // 在未确定最短路径的顶点中选取 dist[j] 最小者 u
        for (int j = 0; j < G->vexNum; j++) {
            if (!final[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }
        if (u == -1) break;     // 剩余顶点均不可达，提前结束
        final[u] = true;        // 将顶点 u 加入已确定集合 S
 
        // 3. 松弛操作：通过新确定的顶点 u 更新其余未确定顶点的最短路径
        for (int v = 0; v < G->vexNum; v++) {
            if (!final[v] && G->arcs[u][v] < INF && dist[u] + G->arcs[u][v] < dist[v]) {
                dist[v] = dist[u] + G->arcs[u][v];  // 更新累加最短距离
                prev[v] = u;                        // 更新路径前驱为 u
            }
        }
    }
 
    // 4. 输出源点 start 到其余各顶点的最短路径长度与具体路径
    printf("【Dijkstra 算法】顶点 %d 到其余各顶点的最短路径结果：\n", start);
    printf("------------------------------------------------------------\n");
    printf("  目标顶点    最短路径长度    具体路径\n");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < G->vexNum; i++) {
        if (i == start) continue;
        printf("  顶点 %d      %-14d  ", i, dist[i]);
        printPath(prev, i);
        printf("\n");
    }
    printf("------------------------------------------------------------\n");
}
 
int main(void) {
    MGraph G;
    createMGraph(&G);
    shortestPathDijkstra(&G, 0);
    return 0;
}
