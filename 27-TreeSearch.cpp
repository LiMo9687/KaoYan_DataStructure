/**
 * 树形查找
 * 二叉排序树Binary Search Tree,BST
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct BSTNode {
    ElemType data;
    struct BSTNode *lchild,*rchild;
}BSTNode,*BSTree;
// BST非递归查找
BSTNode *BSTSearch(BSTree T,ElemType key) {
    while (T!=NULL&&key!=T->data) { // 要么T==NULL跳出循环，要么查找关键字key=当前结点T->key跳出循环
        if (key<T->data) T=T->lchild; // 小于，在左子树找
        else T=T->rchild; // 大于，在右子树找
    }
    return T;
}
// BST递归查找，再次印证拿掉递归不一定需要栈
BSTNode *BSTSearchRecursive(BSTree T,ElemType key) {
    // if (T==NULL) return NULL;
    // if (key==T->data) return T;
    // 上面两句话可由下面一句话替代
    if (T==NULL || key == T->data) return T; // 最终要么是找到要么是找不到，如果找不到就是到了空结点，返回T也是空结点，如果找到了返回T结点
    else if (key<T->data) return BSTSearchRecursive(T->lchild,key);
    else return BSTSearchRecursive(T->rchild,key);
}
// BST递归插入
bool BSTInsert(BSTree &T,ElemType key) {
    if (T==NULL) { // 树为空，插入结点为根节点
        T=new BSTNode;
        T->data=key;
        T->lchild=T->rchild=NULL;
        return true;
    }else if (key==T->data) // 如果存在已存在关键字
        return false;
    else if (key<T->data) // 小于当前结点值插入当前结点的左子树，大于当前结点值插入右子树
        return BSTInsert(T->lchild,key);
    else return BSTInsert(T->rchild,key);
}
// BST构造
void CreateBST(BSTree &T,ElemType keys[],int n) {
    T=NULL;
    for (int i=0;i<n;i++) {
        BSTInsert(T,keys[i]);
    }
}
int main() {
    // 测试数据
    int keys[] = {45, 24, 53, 12, 37, 93, 28, 55};
    int n = sizeof(keys) / sizeof(keys[0]);

    // 1. 构造BST
    BSTree T = NULL;
    CreateBST(T, keys, n);

    cout << "构造BST，插入序列：";
    for (int i = 0; i < n; i++) cout << keys[i] << " ";
    cout << endl;

    // 2. 测试查找
    int searchKeys[] = {37, 55, 100};
    for (int i = 0; i < 3; i++) {
        BSTNode *p = BSTSearch(T, searchKeys[i]);
        if (p) cout << "非递归查找 " << searchKeys[i] << "：找到 " << p->data << endl;
        else cout << "非递归查找 " << searchKeys[i] << "：未找到" << endl;

        p = BSTSearchRecursive(T, searchKeys[i]);
        if (p) cout << "递归查找 " << searchKeys[i] << "：找到 " << p->data << endl;
        else cout << "递归查找 " << searchKeys[i] << "：未找到" << endl;
        cout << endl;
    }

    // 3. 测试插入
    int newKey = 60;
    cout << "插入 " << newKey << "：";
    if (BSTInsert(T, newKey)) cout << "成功" << endl;
    else cout << "失败（已存在）" << endl;

    // 重复插入测试
    cout << "再次插入 " << newKey << "：";
    if (BSTInsert(T, newKey)) cout << "成功" << endl;
    else cout << "失败（已存在）" << endl;

    return 0;
}