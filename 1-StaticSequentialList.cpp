/**
 * 静态分配顺序表
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;


#define MAXSIZE 50
typedef struct {
    ElemType data[MAXSIZE];
    int length;
}SqList;
// 初始化
void InitList(SqList &L) {
    L.length=0;
}
// 判空
bool ListEmpty(SqList L) {
    return L.length==0?true:false;
}
// 求表长
int ListLength(SqList L) {
    return L.length;
}
// 插入：在位序为pos(下标为pos-1)插入e
bool ListInsert(SqList &L,int pos,ElemType e) {
    if (pos<1||pos>L.length+1) return false;
    if (L.length>=MAXSIZE) return false;
    for (int i=L.length-1;i>=pos-1;i--) {
        L.data[i+1]=L.data[i];
    }
    L.data[pos-1]=e;
    L.length++;
    return true;
}
// 删除：删除位序为pos(下标为pos-1)的元素并用e返回
bool ListDelete(SqList &L,int pos,ElemType &e) {
    if (pos<1||pos>L.length) return false;
    e=L.data[pos-1];
    for (int i =pos-1;i<=L.length-2;i++) {
        L.data[i]=L.data[i+1];
    }
    L.length--;
    return true;
}
// 按值查找：返回位序pos(下标为pos-1)
int LocateElem(SqList L,int e) {
    for (int i=0;i<=L.length-1;i++) {
        if (L.data[i]==e) return i+1;
    }
    return 0;
}
// 按位查找：返回位序为pos元素值的指针
ElemType* GetElem(SqList &L,int pos) {
    if (pos<1||pos>L.length) return NULL;
    return &L.data[pos-1];
}
// 遍历
void PrintList(SqList L) {
    for (int i=0;i<=L.length-1;i++) {
        cout<<L.data[i]<<" ";
    }
    cout<<endl;
}
int main() {
    SqList L;
    InitList(L);
    ListInsert(L,1,10);
    ListInsert(L,2,20);
    ListInsert(L,3,30);
    ListInsert(L,4,40);
    ListInsert(L,2,50);
    PrintList(L);
    ElemType e;
    ListDelete(L,2,e);
    cout<<e<<endl;
    PrintList(L);
    int pos=LocateElem(L,20);
    cout<<pos<<endl;
}