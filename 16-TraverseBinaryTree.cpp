/**
 * 二叉树的四种遍历方式(先/中/后/层序)
 * 先序 + 中序 → 可唯一确定二叉树
 * 后序 + 中序 → 可唯一确定二叉树
 * 层序 + 中序 → 可唯一确定二叉树
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXSIZE 100
typedef struct BiTNode {
    ElemType data;
    struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;

// 先序遍历(NLR)Node->Left->Right
void PreOrder(BiTree T) {
    if (!T) return;
    cout<<T->data<<" ";
    PreOrder(T->lchild);
    PreOrder(T->rchild);
}
// 中序遍历(LNR)
void InOrder(BiTree T) {
    if (!T) return;
    InOrder(T->lchild);
    cout<<T->data<<" ";
    InOrder(T->rchild);
}
// 后序遍历(LRN)
void PostOrder(BiTree T) {
    if (!T) return;;
    PostOrder(T->lchild);
    PostOrder(T->rchild);
    cout<<T->data<<" ";
}
// 层序遍历(BFS+Queue)
typedef struct {
    BiTNode **base;
    int front,rear;
}SqQueue;
void InitQueue(SqQueue &Q) {
    Q.base=new BiTNode*[MAXSIZE];
    Q.rear=Q.front=0;
}
bool EnQueue(SqQueue &Q,BiTNode *e) {
    if ((Q.rear+1)%MAXSIZE==Q.front) return false;
    Q.base[Q.rear]=e;
    Q.rear=(Q.rear+1)%MAXSIZE;
    return true;
}
bool DeQueue(SqQueue &Q,BiTNode *&e) {
    if (Q.rear==Q.front) return false;
    e=Q.base[Q.front];
    Q.front=(Q.front+1)%MAXSIZE;
    return true;
}
bool EmptyQueue(SqQueue Q) {
    return Q.rear==Q.front;
}
void LevelOrder(BiTree T) {
    SqQueue Q;
    InitQueue(Q);
    BiTree p;
    EnQueue(Q,T);
    while (!EmptyQueue(Q)) {
        DeQueue(Q,p);
        cout<<p->data<<" ";
        if (p->lchild) EnQueue(Q,p->lchild);
        if (p->rchild) EnQueue(Q,p->rchild);
    }
}
// 利用栈实现非递归中序遍历
typedef struct {
    BiTNode *data[MAXSIZE];
    int top;
}SqStack;
void InitStack(SqStack &S) {
    S.top=-1;
}
bool Push(SqStack &S,BiTNode *e) {
    if (S.top==MAXSIZE-1) return false;
    S.data[++S.top]=e;
    return true;
}
bool Pop(SqStack &S,BiTNode *&e) {
    if (S.top==-1) return false;
    e=S.data[S.top--];
    return true;
}
bool StackEmpty(SqStack S) {
    return S.top==-1;
}
void InOrderNonRecursive(BiTree T) {
    SqStack S;
    BiTNode *p=T;
    BiTNode *q=new BiTNode; // 存放弹出栈顶元素
    InitStack(S);
    while (p||!StackEmpty(S)) {
        if (p) {
            Push(S,p);
            p=p->lchild;
        }else {
            Pop(S,q);
            cout<<q->data<<" ";
            p=q->rchild;
        }
    }
}
int main() {
    //  手动构建测试树：
    //  1
    //  / \
    //  2 3
    //  / \
    //  4 5
    BiTNode n4 = {4, NULL, NULL};
    BiTNode n5 = {5, NULL, NULL};
    BiTNode n2 = {2, &n4, &n5};
    BiTNode n3 = {3, NULL, NULL};
    BiTNode n1 = {1, &n2, &n3};
    BiTree T = &n1;
    cout<<"PreOrder:";
    PreOrder(T);
    cout<<endl;
    cout<<"InOrder:";
    InOrder(T);
    cout<<endl;
    cout<<"PostOrder:";
    PostOrder(T);
    cout<<endl;
    cout<<"LevelOrder:";
    LevelOrder(T);
    cout<<endl;
    cout<<"InOrderNonRecursive:";
    InOrderNonRecursive(T);
    cout<<endl;
}