#include <stdio.h>
#include <stdlib.h>
 
#define MAX_VEX 7
#define INF 99999
 
// 邻接矩阵存储结构
typedef struct {
    int vexs[MAX_VEX];              // 顶点表
    int arcs[MAX_VEX][MAX_VEX];     // 邻接矩阵（存放边权值）
    int vexNum, edgeNum;            // 顶点数与边数
} MGraph;
 
// 邻接表边表结点
typedef struct ArcNode {
    int adjvex;                     // 邻接点下标
    int weight;                     // 边权值
    struct ArcNode *next;           // 指向下一条邻接边
} ArcNode;
 
// 邻接表顶点表结点
typedef struct {
    int data;                       // 顶点编号
    ArcNode *firstarc;              // 指向第一条依附于该顶点的边
} VNode;
 
// 邻接表存储结构
typedef struct {
    VNode adjList[MAX_VEX];         // 顶点数组
    int vexNum, edgeNum;            // 顶点数与边数
} ALGraph;
 
// (1) 建立无向带权图的邻接矩阵
void createMGraph(MGraph *G, int edges[][3], int edgeCount) {
    G->vexNum = MAX_VEX;
    G->edgeNum = edgeCount;
    for (int i = 0; i < G->vexNum; i++) {
        G->vexs[i] = i;
        for (int j = 0; j < G->vexNum; j++) {
            G->arcs[i][j] = (i == j) ? 0 : INF;
        }
    }
    // 无向图对称赋值
    for (int k = 0; k < edgeCount; k++) {
        int u = edges[k][0];
        int v = edges[k][1];
        int w = edges[k][2];
        G->arcs[u][v] = w;
        G->arcs[v][u] = w;
    }
}
 
// 输出邻接矩阵
void printMGraph(const MGraph *G) {
    printf("      ");
    for (int j = 0; j < G->vexNum; j++) {
        printf("%4d", G->vexs[j]);
    }
    printf("\n    --------------------------------\n");
    for (int i = 0; i < G->vexNum; i++) {
        printf("  %d | ", G->vexs[i]);
        for (int j = 0; j < G->vexNum; j++) {
            if (G->arcs[i][j] == INF) {
                printf("   ∞");
            } else {
                printf("%4d", G->arcs[i][j]);
            }
        }
        printf("\n");
    }
}
 
// 尾插法向邻接表顶点 u 插入邻接边 (u, v, w)
void addArcTail(ALGraph *G, int u, int v, int w) {
    ArcNode *node = (ArcNode *)malloc(sizeof(ArcNode));
    node->adjvex = v;
    node->weight = w;
    node->next = NULL;
    if (G->adjList[u].firstarc == NULL) {
        G->adjList[u].firstarc = node;
    } else {
        ArcNode *p = G->adjList[u].firstarc;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = node;
    }
}
 
// (2) 建立无向带权图的邻接表
void createALGraph(ALGraph *G, int edges[][3], int edgeCount) {
    G->vexNum = MAX_VEX;
    G->edgeNum = edgeCount;
    for (int i = 0; i < G->vexNum; i++) {
        G->adjList[i].data = i;
        G->adjList[i].firstarc = NULL;
    }
    // 无向图双向添加边结点
    for (int k = 0; k < edgeCount; k++) {
        int u = edges[k][0];
        int v = edges[k][1];
        int w = edges[k][2];
        addArcTail(G, u, v, w);
        addArcTail(G, v, u, w);
    }
}
 
// 输出邻接表
void printALGraph(const ALGraph *G) {
    for (int i = 0; i < G->vexNum; i++) {
        printf("  顶点 %d", G->adjList[i].data);
        ArcNode *p = G->adjList[i].firstarc;
        while (p != NULL) {
            printf(" -> [%d | 权值:%d]", p->adjvex, p->weight);
            p = p->next;
        }
        printf(" -> NULL\n");
    }
}
 
// 释放邻接表动态内存
void destroyALGraph(ALGraph *G) {
    for (int i = 0; i < G->vexNum; i++) {
        ArcNode *p = G->adjList[i].firstarc;
        while (p != NULL) {
            ArcNode *tmp = p;
            p = p->next;
            free(tmp);
        }
        G->adjList[i].firstarc = NULL;
    }
}
 
int main(void) {
    // 图中 9 条无向带权边：{起点, 终点, 权值}
    int edges[][3] = {
        {0, 1, 28}, {0, 5, 10}, {1, 2, 16},
        {1, 6, 14}, {2, 3, 12}, {3, 4, 22},
        {3, 6, 18}, {4, 5, 25}, {4, 6, 24}
    };
    int edgeCount = sizeof(edges) / sizeof(edges[0]);
 
    MGraph mg;
    ALGraph alg;
    createMGraph(&mg, edges, edgeCount);
    createALGraph(&alg, edges, edgeCount);
 
    printf("【步骤1】无向带权图的邻接矩阵存储结构（顶点数：%d，边数：%d）：\n", mg.vexNum, mg.edgeNum);
    printMGraph(&mg);
 
    printf("\n【步骤2】无向带权图的邻接表存储结构：\n");
    printALGraph(&alg);
 
    destroyALGraph(&alg);
    return 0;
}
