/**
 * 链队列
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct QNode {
    ElemType data;
    struct QNode *next;
}QNode,*QueuePtr;
typedef struct {
    QueuePtr front;
    QueuePtr rear;
}LinkQueue;
void InitQueue(LinkQueue &Q) {
    Q.front=Q.rear=new QNode;
    Q.front->next=NULL;
}
bool QueueEmpty(LinkQueue Q) {
    return Q.front==Q.rear;
}
bool EnQueue(LinkQueue &Q,ElemType e) {
    QNode *p=new QNode;
    p->data=e;
    p->next=NULL;
    Q.rear->next=p;
    Q.rear=p;
    return true;
}
bool DeQueue(LinkQueue &Q,ElemType &e) {
    if (QueueEmpty(Q)) return false;
    QNode *p=Q.front->next;
    e=p->data;
    Q.front->next=p->next;
    if (Q.rear==p) Q.rear=Q.front;
    free(p);
    return true;
}
ElemType GetHead(LinkQueue Q) {
    if (!QueueEmpty(Q)) return Q.front->next->data;
}

int main() {
    LinkQueue Q;
    InitQueue(Q);
    EnQueue(Q,11);
    EnQueue(Q,22);
    EnQueue(Q,33);
    ElemType e;
    cout<<GetHead(Q)<<endl;
    while (!QueueEmpty(Q)) {
        DeQueue(Q,e);
        cout<<e<<" ";
    }
    cout<<endl;
    return 0;
}