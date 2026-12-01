#include <stdio.h>
#include <stdlib.h>
 
#define COUNT 10
 
// 二叉排序树结点定义
typedef struct BSTNode {
    char data;
    struct BSTNode *lchild;
    struct BSTNode *rchild;
} BSTNode;
 
// 向二叉排序树递归插入关键字（二级指针回传新结点）
void insertBST(BSTNode **root, char key) {
    if (*root == NULL) {
        BSTNode *node = (BSTNode *)malloc(sizeof(BSTNode));
        node->data = key;
        node->lchild = NULL;
        node->rchild = NULL;
        *root = node;
        return;
    }
    if (key < (*root)->data) {
        insertBST(&((*root)->lchild), key);
    } else if (key > (*root)->data) {
        insertBST(&((*root)->rchild), key);
    }
}
 
// 递归先序遍历
void preOrder(const BSTNode *root) {
    if (root == NULL) return;
    printf("%c ", root->data);
    preOrder(root->lchild);
    preOrder(root->rchild);
}
 
// 递归中序遍历（验证 BST 升序性质）
void inOrder(const BSTNode *root) {
    if (root == NULL) return;
    inOrder(root->lchild);
    printf("%c ", root->data);
    inOrder(root->rchild);
}
 
// 递归横向打印二叉排序树结构（右子树在上，左子树在下）
void printTree(const BSTNode *root, int depth) {
    if (root == NULL) return;
    printTree(root->rchild, depth + 1);
    for (int i = 0; i < depth; i++) {
        printf("    ");
    }
    printf("|-- %c\n", root->data);
    printTree(root->lchild, depth + 1);
}
 
// 在二叉排序树中查找目标字母，统计比较次数并输出查找路径
const BSTNode *searchBST(const BSTNode *root, char target, int *cmpCount) {
    *cmpCount = 0;
    const BSTNode *p = root;
    printf("  查找路径: ");
    while (p != NULL) {
        (*cmpCount)++;
        printf("%c", p->data);
        if (target == p->data) {
            printf(" (命中)\n");
            return p;
        } else if (target < p->data) {
            printf(" -> ");
            p = p->lchild;
        } else {
            printf(" -> ");
            p = p->rchild;
        }
    }
    printf("NULL (未找到)\n");
    return NULL;
}
 
// 释放二叉排序树动态内存
void destroyBST(BSTNode *root) {
    if (root == NULL) return;
    destroyBST(root->lchild);
    destroyBST(root->rchild);
    free(root);
}
 
int main() {
    BSTNode *root = NULL;
    char ch;
 
    printf("【步骤 1】请手工输入 %d 个字母（以空格分隔）: ", COUNT);
    for (int i = 0; i < COUNT; i++) {
        scanf(" %c", &ch);
        insertBST(&root, ch);
    }
 
    printf("\n【步骤 2】二叉排序树结构（逆时针旋转 90° 显示）：\n");
    printTree(root, 0);
 
    printf("\n【步骤 3】遍历序列验证：\n");
    printf("  先序遍历序列: ");
    preOrder(root);
    printf("\n  中序遍历序列: ");
    inOrder(root);
    printf("\n\n");
 
    char target;
    int cmpCount = 0;
    for (int t = 1; t <= 2; t++) {
        printf("【测试 %d】请输入待查找的字母: ", t);
        scanf(" %c", &target);
        const BSTNode *res = searchBST(root, target, &cmpCount);
        if (res != NULL) {
            printf("  查找结果: 成功！在二叉排序树中找到字母 '%c'，比较次数: %d\n\n",
                   target, cmpCount);
        } else {
            printf("  查找结果: 失败！二叉排序树中不存在字母 '%c'，比较次数: %d\n\n",
                   target, cmpCount);
        }
    }
 
    destroyBST(root);
    return 0;
}
