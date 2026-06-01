/**
 * 链栈
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct StackNode {
    ElemType data;
    struct StackNode *next;
}StackNode,*LinkStack;

bool InitStack(LinkStack &S) {
    S=NULL;
    return true;
}
bool StackEmpty(LinkStack S) {
    return S==NULL;
}
bool Push(LinkStack &S,ElemType e) {
    StackNode *p = new StackNode;
    p->data=e;
    p->next=S;
    S=p;
    return true;
}
bool Pop(LinkStack &S,ElemType &e) {
    if (StackEmpty(S)) return false;
    StackNode *p=S;
    e=S->data;
    S=S->next;
    free(p);
    return true;
}

int main() {
    LinkStack S;
    InitStack(S);
    Push(S,10);
    Push(S,20);
    Push(S,30);
    Push(S,40);
    ElemType e;
    while (!StackEmpty(S)) {
        Pop(S,e);
        cout<<e<<endl;
    }
    return 0;
}