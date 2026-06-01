/**
 * 顺序栈
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXSIZE 50
typedef struct {
    ElemType data[MAXSIZE];
    int top;
}SqStack;

// 初始化
void InitStack(SqStack &S) {
    S.top=-1;
}

// 判空
bool StackEmpty(SqStack S) {
    return S.top==-1;
}
// 入栈
bool Push(SqStack &S,ElemType e) {
    if (S.top==MAXSIZE-1) return false;
    S.data[++S.top]=e;
    return true;
}
// 出栈
bool Pop(SqStack &S,ElemType &e) {
    if (StackEmpty(S)) return false;
    e=S.data[S.top--];
    return true;
}
// 读栈顶元素
bool GetTop(SqStack S,ElemType &e) {
    if (StackEmpty(S)) return false;
    e=S.data[S.top];
    return true;
}

int main() {
    SqStack S;
    InitStack(S);
    Push(S,10);
    Push(S,20);
    Push(S,30);
    Push(S,40);
    ElemType e;
    GetTop(S,e);
    cout<<e<<endl;
    while (!StackEmpty(S)) {
        Pop(S,e);
        cout<<e<<endl;
    }
    return 0;
}