/**
 * 二叉树的基本操作
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef char ElemType;
#define MAXSIZE 100
typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;
// 创建二叉树
void CreateBiTree(BiTree &T) {
    ElemType ch;
    cin>>ch;
    if (ch=='#') T=NULL;
    else {
        T=new BiTNode;
        T->data=ch;
        CreateBiTree(T->lchild); // 递归创建左子树
        CreateBiTree(T->rchild); // 递归创建右子树
    }
}
// 复制二叉树
void Copy(BiTree T,BiTree &NT) {
    if (!T) {
        NT=NULL;
        return;
    }else {
        NT=new BiTNode;
        NT->data=T->data;
        Copy(T->lchild,NT->lchild); // 递归复制左子树
        Copy(T->rchild,NT->rchild); // 递归复制右子树
    }
}
// 计算二叉树深度
int Depth(BiTree T) {
    if (!T) return 0;
    else {
        int m=Depth(T->lchild);
        int n=Depth(T->rchild);
        return m>n?m+1:n+1;
    }
}
// 统计二叉树中结点个数
int NodeCount(BiTree T) {
    if (!T) return 0;
    else return NodeCount(T->lchild)+NodeCount(T->rchild)+1;
}
int main() {
    cout << "========== 二叉树基本操作测试 ==========" << endl;

    // 测试1：创建二叉树
    cout << "请输入二叉树的先序遍历序列（空节点用#表示）：" << endl;
    cout << "例如：ABD##E##C#F## 表示如下树：" << endl;
    cout << "        A" << endl;
    cout << "       / \\" << endl;
    cout << "      B   C" << endl;
    cout << "     / \\   \\" << endl;
    cout << "    D   E   F" << endl;
    cout << "请输入：";

    BiTree T = NULL;
    CreateBiTree(T);

    // 测试2：计算二叉树深度
    cout << "\n二叉树的深度为: " << Depth(T) << endl;

    // 测试3：统计二叉树中结点个数
    cout << "二叉树中结点个数为: " << NodeCount(T) << endl;

    // 测试4：复制二叉树
    BiTree NT = NULL;
    Copy(T, NT);
    cout << "\n复制完成！" << endl;

    // 验证复制结果
    cout << "原二叉树深度: " << Depth(T) << endl;
    cout << "复制二叉树深度: " << Depth(NT) << endl;
    cout << "原二叉树结点数: " << NodeCount(T) << endl;
    cout << "复制二叉树结点数: " << NodeCount(NT) << endl;

    // 测试5：创建另一棵二叉树（空树测试）
    cout << "\n========== 空树测试 ==========" << endl;
    BiTree emptyTree = NULL;
    cout << "空树的深度: " << Depth(emptyTree) << endl;
    cout << "空树的结点数: " << NodeCount(emptyTree) << endl;

    BiTree copyEmpty = NULL;
    Copy(emptyTree, copyEmpty);
    cout << "空树复制成功！" << endl;

    // 测试6：创建一棵只有根节点的二叉树
    cout << "\n========== 单节点树测试 ==========" << endl;
    cout << "请输入只有根节点的树（例如：A##）：";
    BiTree singleTree = NULL;
    CreateBiTree(singleTree);
    cout << "单节点树深度: " << Depth(singleTree) << endl;
    cout << "单节点树结点数: " << NodeCount(singleTree) << endl;

    cout << "\n========== 测试完成 ==========" << endl;

    return 0;
}