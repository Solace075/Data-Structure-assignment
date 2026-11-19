#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100

typedef struct BiTNode {
    char data;
    struct BiTNode *lchild;
    struct BiTNode *rchild;
} BiTNode, *BiTree;

// (1) 利用括号表示法字符串创建二叉树的二叉链式存储结构
BiTree createBiTreeFromStr(const char *str) {
    BiTNode *stack[MAX_NODES];
    int top = -1;
    BiTNode *p = NULL;
    BiTree root = NULL;
    int k = 0; // k=1表示处理左孩子，k=2表示处理右孩子

    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];
        switch (ch) {
            case '(':
                stack[++top] = p;
                k = 1;// 关键修正：进入下一层括号时必须将标志位重置为 1（左孩子）
                break;
            case ')':
                top--;
                break;
            case ',':
                k = 2;
                break;
            default:
                p = (BiTNode *)malloc(sizeof(BiTNode));
                p->data = ch;
                p->lchild = NULL;
                p->rchild = NULL;
                if (root == NULL) {
                    root = p;
                } else {
                    if (k == 1) {
                        stack[top]->lchild = p;
                    } else if (k == 2) {
                        stack[top]->rchild = p;
                    }
                }
                break;
        }
    }
    return root;
}

// (2) 以括号表示法输出二叉树
void dispBiTree(BiTree T) {
    if (T != NULL) {
        printf("%c", T->data);
        if (T->lchild != NULL || T->rchild != NULL) {
            printf("(");
            dispBiTree(T->lchild);
            if (T->rchild != NULL) {
                printf(",");
                dispBiTree(T->rchild);
            }
            printf(")");
        }
    }
}

// (3) 在二叉树中查找值为 x 的结点
BiTNode* findNode(BiTree T, char x) {
    if (T == NULL) {
        return NULL;
    }
    if (T->data == x) {
        return T;
    }
    BiTNode *p = findNode(T->lchild, x);
    if (p != NULL) {
        return p;
    }
    return findNode(T->rchild, x);
}

// (4) 计算二叉树的结点总数
int countNodes(BiTree T) {
    if (T == NULL) {
        return 0;
    }
    return 1 + countNodes(T->lchild) + countNodes(T->rchild);
}

// 计算二叉树的叶子结点个数
int countLeafNodes(BiTree T) {
    if (T == NULL) {
        return 0;
    }
    if (T->lchild == NULL && T->rchild == NULL) {
        return 1;
    }
    return countLeafNodes(T->lchild) + countLeafNodes(T->rchild);
}

// 计算二叉树的度（所有结点度的最大值）
int getTreeDegree(BiTree T) {
    if (T == NULL) {
        return 0;
    }
    int currDeg = 0;
    if (T->lchild != NULL) currDeg++;
    if (T->rchild != NULL) currDeg++;

    int leftMax = getTreeDegree(T->lchild);
    int rightMax = getTreeDegree(T->rchild);
    int maxDeg = currDeg;
    if (leftMax > maxDeg) maxDeg = leftMax;
    if (rightMax > maxDeg) maxDeg = rightMax;
    return maxDeg;
}

// 计算二叉树的高度（深度）
int getTreeHeight(BiTree T) {
    if (T == NULL) {
        return 0;
    }
    int leftH = getTreeHeight(T->lchild);
    int rightH = getTreeHeight(T->rchild);
    return (leftH > rightH ? leftH : rightH) + 1;
}

// 释放二叉树内存
void destroyBiTree(BiTree T) {
    if (T != NULL) {
        destroyBiTree(T->lchild);
        destroyBiTree(T->rchild);
        free(T);
    }
}

int main(void) {
    const char *str = "A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))";
    printf("【步骤1】利用字符串 \"%s\" 创建二叉链表存储结构。\n", str);
    BiTree T = createBiTreeFromStr(str);

    printf("\n【步骤2】输出该二叉树（括号表示法）：\n");
    printf("二叉树输出：");
    dispBiTree(T);
    printf("\n");

    char target = 'H';
    printf("\n【步骤3】查找并输出 '%c' 结点的左、右孩子结点值：\n", target);
    BiTNode *hNode = findNode(T, target);
    if (hNode != NULL) {
        printf("'%c' 结点的左孩子：", target);
        if (hNode->lchild != NULL) printf("%c\n", hNode->lchild->data);
        else printf("无\n");

        printf("'%c' 结点的右孩子：", target);
        if (hNode->rchild != NULL) printf("%c\n", hNode->rchild->data);
        else printf("无\n");
    } else {
        printf("未找到结点 '%c'。\n", target);
    }

    printf("\n【步骤4】输出该二叉树的统计信息：\n");
    printf("二叉树的结点个数：%d\n", countNodes(T));
    printf("二叉树的叶子结点个数：%d\n", countLeafNodes(T));
    printf("二叉树的度：%d\n", getTreeDegree(T));
    printf("二叉树的高度：%d\n", getTreeHeight(T));

    destroyBiTree(T);
    return 0;
}
