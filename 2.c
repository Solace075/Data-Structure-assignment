#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100

// 二叉链表结点定义
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild;
    struct BiTNode *rchild;
} BiTNode, *BiTree;

// 线索二叉树结点定义（ltag/rtag: 0表示指向孩子，1表示指向前驱/后继线索）
typedef struct ThreadNode {
    char data;
    struct ThreadNode *lchild, *rchild;
    int ltag, rtag;
} ThreadNode, *ThreadTree;

// 利用括号表示法字符串创建普通二叉链表
BiTree createBiTreeFromStr(const char *str) {
    BiTNode *stack[MAX_NODES];
    int top = -1;
    BiTNode *p = NULL;
    BiTree root = NULL;
    int k = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];
        switch (ch) {
            case '(':
                stack[++top] = p;
                k = 1;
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
                p->lchild = p->rchild = NULL;
                if (root == NULL) root = p;
                else if (k == 1) stack[top]->lchild = p;
                else if (k == 2) stack[top]->rchild = p;
                break;
        }
    }
    return root;
}

// 1. 先序遍历（递归）
void preOrderRecursive(BiTree T) {
    if (T != NULL) {
        printf("%c ", T->data);
        preOrderRecursive(T->lchild);
        preOrderRecursive(T->rchild);
    }
}

// 2. 中序遍历（递归）
void inOrderRecursive(BiTree T) {
    if (T != NULL) {
        inOrderRecursive(T->lchild);
        printf("%c ", T->data);
        inOrderRecursive(T->rchild);
    }
}

// 3. 后序遍历（递归）
void postOrderRecursive(BiTree T) {
    if (T != NULL) {
        postOrderRecursive(T->lchild);
        postOrderRecursive(T->rchild);
        printf("%c ", T->data);
    }
}

// 4. 先序遍历（非递归）
// 改正1：先序非递归遍历沿左链入栈访问，弹栈后转向右子树
void preOrderNonRecursive(BiTree T) {
    BiTNode *stack[MAX_NODES];
    int top = -1;
    BiTNode *p = T;
    while (p != NULL || top != -1) {
        while (p != NULL) {
            printf("%c ", p->data);
            stack[++top] = p;
            p = p->lchild;
        }
        if (top != -1) {
            p = stack[top--];
            p = p->rchild;
        }
    }
}



// 5. 中序遍历（非递归）
void inOrderNonRecursive(BiTree T) {
    BiTNode *stack[MAX_NODES];
    int top = -1;
    BiTNode *p = T;
    while (p != NULL || top != -1) {
        while (p != NULL) {
            stack[++top] = p;
            p = p->lchild;
        }
        if (top != -1) {
            p = stack[top--];
            printf("%c ", p->data);
            p = p->rchild;
        }
    }
}

// 6. 后序遍历（非递归，使用 prev 记录最近访问结点）
void postOrderNonRecursive(BiTree T) {
    BiTNode *stack[MAX_NODES];
    int top = -1;
    BiTNode *p = T;
    BiTNode *prev = NULL;
    while (p != NULL || top != -1) {
        while (p != NULL) {
            stack[++top] = p;
            p = p->lchild;
        }
        p = stack[top];
        if (p->rchild == NULL || p->rchild == prev) {
            printf("%c ", p->data);
            top--;
            prev = p;
            p = NULL; // 关键：当前子树已访问完毕，置 p 为 NULL 以继续弹栈
        } else {
            p = p->rchild;
        }
    }
}

// 7. 构造并遍历中序线索二叉树（对应实验目的3：线索二叉树的遍历）
ThreadTree copyToThreadTree(BiTree T) {
    if (T == NULL) return NULL;
    ThreadNode *node = (ThreadNode *)malloc(sizeof(ThreadNode));
    node->data = T->data;
    node->ltag = node->rtag = 0;
    node->lchild = copyToThreadTree(T->lchild);
    node->rchild = copyToThreadTree(T->rchild);
    return node;
}

ThreadNode *preThread = NULL;
void inThreading(ThreadTree p) {
    if (p != NULL) {
        inThreading(p->lchild);
        if (p->lchild == NULL) {
            p->ltag = 1;
            p->lchild = preThread;
        }
        if (preThread != NULL && preThread->rchild == NULL) {
            preThread->rtag = 1;
            preThread->rchild = p;
        }
        preThread = p;
        inThreading(p->rchild);
    }
}

void createInThreadTree(ThreadTree T) {
    preThread = NULL;
    if (T != NULL) {
        inThreading(T);
        if (preThread->rchild == NULL) {
            preThread->rtag = 1;
        }
    }
}

void traverseInThreadTree(ThreadTree T) {
    ThreadNode *p = T;
    while (p != NULL) {
        while (p->ltag == 0) {
            p = p->lchild;
        }
        printf("%c ", p->data);
        while (p->rtag == 1 && p->rchild != NULL) {
            p = p->rchild;
            printf("%c ", p->data);
        }
        p = p->rchild;
    }
}

void destroyBiTree(BiTree T) {
    if (T != NULL) {
        destroyBiTree(T->lchild);
        destroyBiTree(T->rchild);
        free(T);
    }
}

int main(void) {
    const char *str = "A(B(D,E(H(J,K(L,M(,N))))),C(F,G(,I)))";
    BiTree T = createBiTreeFromStr(str);

    printf("【步骤1】二叉树的递归遍历算法输出：\n");
    printf("  先序遍历（递归）  ：");
    preOrderRecursive(T);
    printf("\n  中序遍历（递归）  ：");
    inOrderRecursive(T);
    printf("\n  后序遍历（递归）  ：");
    postOrderRecursive(T);
    printf("\n");

    printf("\n【步骤2】二叉树的非递归遍历算法输出：\n");
    printf("  先序遍历（非递归）：");
    preOrderNonRecursive(T);
    printf("\n  中序遍历（非递归）：");
    inOrderNonRecursive(T);
    printf("\n  后序遍历（非递归）：");
    postOrderNonRecursive(T);
    printf("\n");

    printf("\n【步骤3】中序线索二叉树的构造与非递归遍历输出：\n");
    ThreadTree TT = copyToThreadTree(T);
    createInThreadTree(TT);
    printf("  中序线索化遍历    ：");
    traverseInThreadTree(TT);
    printf("\n");

    destroyBiTree(T);
    return 0;
}













