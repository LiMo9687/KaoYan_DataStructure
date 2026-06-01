/**
 * 顺序循环队列(省去一个存储空间)
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXSIZE 50
typedef struct {
    ElemType *base;
    int front,rear;
}SqQueue;

void InitQueue(SqQueue &Q) {
    Q.base=new ElemType[MAXSIZE];
    Q.rear=Q.front=0;
}
bool QueueEmpty(SqQueue Q) {
    return Q.front==Q.rear;
}
bool QueueFull(SqQueue Q) {
    return (Q.rear+1)%MAXSIZE==Q.front;
}
int QueueLength(SqQueue Q) {
    return (Q.rear-Q.front+MAXSIZE)%MAXSIZE;
}
bool EnQueue(SqQueue &Q,ElemType e) {
    if (QueueFull(Q)) return false;
    Q.base[Q.rear]=e;
    Q.rear=(Q.rear+1)%MAXSIZE;
    return true;
}
bool DeQueue(SqQueue &Q,ElemType &e) {
    if (QueueEmpty(Q)) return false;
    e=Q.base[Q.front];
    Q.front=(Q.front+1)%MAXSIZE;
    return true;
}
int main() {
    SqQueue Q;
    InitQueue(Q);
    for (int i=1;i<=100;i++) {
        EnQueue(Q,i);
    }
    ElemType e;
    while (!QueueEmpty(Q)) {
        DeQueue(Q,e);
        cout<<e<<" ";
    }
    cout<<endl;
    return 0;
}