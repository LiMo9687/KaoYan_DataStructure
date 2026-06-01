/**
 * 线索二叉树
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXSIZE 100

typedef struct BiThrNode {
    ElemType data;
    struct BiThrNode *lchild, *rchild;
    int ltag, rtag; // 0孩子1线索
} BiThrNode, *BiThrTree;

// 全局前驱指针(线索化时使用)
BiThrNode *pre = NULL;
// 中序线索化(访问节点时建立线索)
void InThreading(BiThrTree T) {
    if (T) {
        InThreading(T->lchild); // 左子树递归线索化
        if (!T->lchild) {
            // 当前结点没有左孩子
            T->ltag = 1; // 线索为1
            T->lchild = pre;
        }
        // else分支加了会报错，其实没必要加，默认初值就是0
        // else {
        //     T->ltag = 0; // 孩子为0
        // }
        if (pre && !pre->rchild) {
            // 前驱结点(不为NULL)的右孩子为空
            pre->rtag = 1;
            pre->rchild = T; // pre的右孩子指针指向后继T
        }
        // else {
        //     pre->rtag = 0;
        // }
        pre = T;
        InThreading(T->rchild); // 右子树递归线索化
    }
}
// 中序线索二叉树
void CreateInThrTree(BiThrTree T) {
    pre=NULL;
    if (T) {
        InThreading(T);
        pre->rchild=NULL;
        pre->rtag=1;
    }
}
// 中序线索二叉树找中序后继
// 找到以P为根的子树中第一个被中序遍历的结点
BiThrNode *Firstnode(BiThrNode *p) {
    while (p->ltag==0) p=p->lchild;
    return p;
}
// 在中序线索二叉树中找到结点p的后继结点
BiThrNode *Nextnode(BiThrNode *p) {
    if (p->rtag==0) return Firstnode(p->rchild);
    else return p->rchild;
}
// 对中序线索二叉树进行中序遍历
void InOrder(BiThrTree T) {
    for (BiThrNode *p=Firstnode(T);p!=NULL;p=Nextnode(p)) {
        cout<<p->data<<" ";
    }
}
// 中序线索二叉树找中序前驱
// 找到以P为根的子树中最后一个被中序遍历的结点
BiThrNode *InLastnode(BiThrNode *p) {
    while (p->rtag==0) p=p->rchild;
    return p;
}
// 在中序线索二叉树中找到结点p的前驱结点
BiThrNode *InPrenode(BiThrNode *p) {
    if (p->ltag==0) return InLastnode(p->lchild);
    else return p->lchild;
}
// 对中序线索二叉树进行逆向中序遍历
void ReverseInOrder(BiThrTree T) {
    for (BiThrNode *p=InLastnode(T);p!=NULL;p=InPrenode(p)) {
        cout<<p->data<<" ";
    }
}
// 先序线索化
void PreThreading(BiThrTree T) {
    if (T) {
        if (!T->lchild) {
            // 当前结点没有左孩子
            T->ltag = 1; // 线索为1
            T->lchild = pre;
        }
        // else {
        //     T->ltag = 0; // 孩子为0
        // }
        if (pre && !pre->rchild) {
            // 前驱结点(不为NULL)的右孩子为空
            pre->rtag = 1;
            pre->rchild = T; // pre的右孩子指针指向后继T
        }
        // else {
        //     pre->rtag = 0;
        // }
        pre = T;
        if (T->ltag == 0) {
            // 左孩子是真正的孩子才递归
            PreThreading(T->lchild); // 左子树递归线索化
        }
        if (T->rtag == 0) {
            // 右孩子是真正的孩子才递归
            PreThreading(T->rchild); // 右子树递归线索化
        }
    }
}
// 先序线索二叉树
void CreatePreThrTree(BiThrTree T) {
    pre=NULL;
    if (T) {
        PreThreading(T);
        if (!pre->rchild)
            pre->rtag=1;
    }
}
// 先序线索二叉树找先序后继
BiThrNode *PreNextnode(BiThrNode *p) {
    // 1、p有左孩子
    if (p->ltag==0) return p->lchild;
    // 2、p没有左孩子，但有右孩子
    else if (p->rtag==0) return p->rchild;
    // 3、p既没有左孩子也没有右孩子
    else return p->rchild;
}
// 对先序线索二叉树进行先序遍历
void PreOrder(BiThrTree T) {
    for (BiThrNode *p=T;p!=NULL;p=PreNextnode(p)) {
        cout<<p->data<<" ";
    }
}
// 后序线索化
void PostThreading(BiThrTree T) {
    if (T) {
        PostThreading(T->lchild); // 左子树递归线索化
        PostThreading(T->rchild); // 右子树递归线索化
        if (!T->lchild) {
            // 当前结点没有左孩子
            T->ltag = 1; // 线索为1
            T->lchild = pre;
        }
        // else {
        //     T->ltag = 0; // 孩子为0
        // }
        if (pre && !pre->rchild) {
            // 前驱结点(不为NULL)的右孩子为空
            pre->rtag = 1;
            pre->rchild = T; // pre的右孩子指针指向后继T
        }
        // else {
        //     pre->rtag = 0;
        // }
        pre = T;
    }
}
// 后序线索二叉树
void CreatePostThrTree(BiThrTree T) {
    pre=NULL;
    if (T) {
        PostThreading(T);
        if (!pre->rchild)
            pre->rtag=1;
    }
}
// 后续线索二叉树找后续前驱
BiThrNode *PostPrenode(BiThrNode *p) {
    // 1、p有右孩子
    if (p->rtag==0) return p->rchild;
    // 2、p没有右孩子，但有左孩子
    if (p->ltag==0) return p->lchild;
    // 3、p左右都是线索
    else return p->lchild;
}
// 对后续线索二叉树进行逆向后续遍历
void ReversePostOrder(BiThrTree T) {
    for (BiThrNode *p=T;p!=NULL;p=PostPrenode(p)) {
        cout<<p->data<<" ";
    }
}
int main() {
    // 手动构建测试树：
    //         A(1)
    //        /    \
    //     B(2)    C(3)
    //     /  \      \
    //   D(4) E(5)   F(6)

    // 创建叶子节点
    BiThrNode n4 = {4, NULL, NULL, 0, 0};
    BiThrNode n5 = {5, NULL, NULL, 0, 0};
    BiThrNode n6 = {6, NULL, NULL, 0, 0};

    // 创建中间节点
    BiThrNode n2 = {2, &n4, &n5, 0, 0};
    BiThrNode n3 = {3, NULL, &n6, 0, 0};

    // 创建根节点
    BiThrNode n1 = {1, &n2, &n3, 0, 0};

    cout << "========== 中序线索二叉树测试 ==========" << endl;
    cout << "中序遍历序列: D(4) B(2) E(5) A(1) C(3) F(6)" << endl;
    cout << "正向中序遍历: ";
    CreateInThrTree(&n1);
    InOrder(&n1);
    cout << endl;

    cout << "逆向中序遍历: ";
    ReverseInOrder(&n1);
    cout << endl;

    // 测试查找特定节点的前驱和后继
    cout << "\n中序后继测试:" << endl;
    cout << "节点4的后继: " << Nextnode(&n4)->data << " (应为2)" << endl;
    cout << "节点2的后继: " << Nextnode(&n2)->data << " (应为5)" << endl;
    cout << "节点5的后继: " << Nextnode(&n5)->data << " (应为1)" << endl;
    cout << "节点1的后继: " << Nextnode(&n1)->data << " (应为3)" << endl;
    cout << "节点3的后继: " << Nextnode(&n3)->data << " (应为6)" << endl;

    cout << "\n中序前驱测试:" << endl;
    cout << "节点4的前驱: " << (InPrenode(&n4) ? to_string(InPrenode(&n4)->data) : "NULL") << " (应为NULL)" << endl;
    cout << "节点2的前驱: " << InPrenode(&n2)->data << " (应为4)" << endl;
    cout << "节点5的前驱: " << InPrenode(&n5)->data << " (应为2)" << endl;
    cout << "节点1的前驱: " << InPrenode(&n1)->data << " (应为5)" << endl;
    cout << "节点3的前驱: " << InPrenode(&n3)->data << " (应为1)" << endl;
    cout << "节点6的前驱: " << InPrenode(&n6)->data << " (应为3)" << endl;

    cout << "\n========== 先序线索二叉树测试 ==========" << endl;
    cout << "先序遍历序列: A(1) B(2) D(4) E(5) C(3) F(6)" << endl;

    // 重新构建树（因为线索化会修改指针）
    BiThrNode n4_pre = {4, NULL, NULL, 0, 0};
    BiThrNode n5_pre = {5, NULL, NULL, 0, 0};
    BiThrNode n6_pre = {6, NULL, NULL, 0, 0};
    BiThrNode n2_pre = {2, &n4_pre, &n5_pre, 0, 0};
    BiThrNode n3_pre = {3, NULL, &n6_pre, 0, 0};
    BiThrNode n1_pre = {1, &n2_pre, &n3_pre, 0, 0};

    cout << "正向先序遍历: ";
    CreatePreThrTree(&n1_pre);
    PreOrder(&n1_pre);
    cout << endl;

    cout << "\n先序后继测试:" << endl;
    cout << "节点1的后继: " << PreNextnode(&n1_pre)->data << " (应为2)" << endl;
    cout << "节点2的后继: " << PreNextnode(&n2_pre)->data << " (应为4)" << endl;
    cout << "节点4的后继: " << PreNextnode(&n4_pre)->data << " (应为5)" << endl;
    cout << "节点5的后继: " << PreNextnode(&n5_pre)->data << " (应为3)" << endl;
    cout << "节点3的后继: " << PreNextnode(&n3_pre)->data << " (应为6)" << endl;

    cout << "\n========== 后序线索二叉树测试 ==========" << endl;
    cout << "后序遍历序列: D(4) E(5) B(2) F(6) C(3) A(1)" << endl;

    // 重新构建树
    BiThrNode n4_post = {4, NULL, NULL, 0, 0};
    BiThrNode n5_post = {5, NULL, NULL, 0, 0};
    BiThrNode n6_post = {6, NULL, NULL, 0, 0};
    BiThrNode n2_post = {2, &n4_post, &n5_post, 0, 0};
    BiThrNode n3_post = {3, NULL, &n6_post, 0, 0};
    BiThrNode n1_post = {1, &n2_post, &n3_post, 0, 0};

    cout << "逆向后序遍历(从根开始找前驱): ";
    CreatePostThrTree(&n1_post);
    ReversePostOrder(&n1_post);
    cout << endl;

    cout << "\n后序前驱测试:" << endl;
    cout << "节点1的前驱: " << PostPrenode(&n1_post)->data << " (应为3)" << endl;
    cout << "节点3的前驱: " << PostPrenode(&n3_post)->data << " (应为6)" << endl;
    cout << "节点6的前驱: " << PostPrenode(&n6_post)->data << " (应为2)" << endl;
    cout << "节点2的前驱: " << PostPrenode(&n2_post)->data << " (应为5)" << endl;
    cout << "节点5的前驱: " << PostPrenode(&n5_post)->data << " (应为4)" << endl;

    cout << "\n========== 测试完成 ==========" << endl;

    return 0;
}