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
 
// 初始化并建立给定无向带权图的邻接矩阵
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
 
// 深度优先遍历递归核心函数（DFS）
void DFS(const MGraph *G, int v, bool visited[]) {
    visited[v] = true;                  // 标记当前顶点已访问
    printf("%d ", G->vexs[v]);          // 输出当前顶点
    for (int j = 0; j < G->vexNum; j++) {
        // 若存在边且邻接点未访问，则递归深入
        if (G->arcs[v][j] > 0 && G->arcs[v][j] < INF && !visited[j]) {
            DFS(G, j, visited);
        }
    }
}
 
// 从指定起点执行深度优先遍历
void DFSTraverse(const MGraph *G, int start) {
    bool visited[MAX_VEX] = {false};
    DFS(G, start, visited);
    // 若图不连通，继续遍历剩余未访问连通分量
    for (int i = 0; i < G->vexNum; i++) {
        if (!visited[i]) {
            DFS(G, i, visited);
        }
    }
}
 
// 从指定起点执行广度优先遍历（BFS，借助顺序循环队列）
void BFSTraverse(const MGraph *G, int start) {
    bool visited[MAX_VEX] = {false};
    int queue[MAX_VEX * 4];
    int front = 0, rear = 0;
 
    // 起点入队并立即标记为已访问
    visited[start] = true;
    queue[rear++] = start;
 
    while (front < rear) {
        int u = queue[front++];         // 队头顶点出队
        printf("%d ", G->vexs[u]);      // 访问并输出出队顶点
        // 扫描 u 的所有邻接点
        for (int j = 0; j < G->vexNum; j++) {
            if (G->arcs[u][j] > 0 && G->arcs[u][j] < INF && !visited[j]) {
                visited[j] = true;      // 入队时立即标记，防止重复入队
                queue[rear++] = j;
            }
        }
    }
}
 
int main(void) {
    MGraph G;
    createMGraph(&G);
 
    printf("【步骤1】以顶点 0 为起点的深度优先遍历（DFS）序列：\n");
    printf("  DFS 遍历结果：");
    DFSTraverse(&G, 0);
    printf("\n");
 
    printf("\n【步骤2】以顶点 0 为起点的广度优先遍历（BFS）序列：\n");
    printf("  BFS 遍历结果：");
    BFSTraverse(&G, 0);
    printf("\n");
 
    return 0;
}
