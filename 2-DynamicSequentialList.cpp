/**
 * 动态分配顺序表
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
#define INITSIZE 100
typedef struct {
    ElemType *data;
    int capacity,length;
} SqList;
// 初始化
void InitList(SqList &L) {
    L.data=new ElemType[INITSIZE];
    L.capacity=INITSIZE;
    L.length=0;
}
// 动态增加容量
bool IncreaseSize(SqList &L,int len) {
    ElemType *tmp=L.data;
    L.data=new ElemType[L.capacity+len];
    if (!L.data) return false;
    for (int i=0;i<=L.length-1;i++) {
        L.data[i]=tmp[i];
    }
    L.capacity+=len;
    free(tmp);
    return true;
}
// 动态销毁
void DestroySqList(SqList &L) {
    if (L.data) {
        free(L.data);
        L.data=NULL;
    }
    L.capacity=0;
    L.length=0;
}
int main() {
    SqList L;
    InitList(L);
    cout<<"L.capacity:"<<L.capacity<<",L.length:"<<L.length<<endl;
    DestroySqList(L);
    cout<<"L.capacity:"<<L.capacity<<",L.length:"<<L.length<<endl;
}