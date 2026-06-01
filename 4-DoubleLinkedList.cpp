/**
 * 双向链表(循环、带头节点)
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct DuLNode {
    ElemType data;
    struct DuLNode *prior,*next;
}DuLNode,*DuLinkList;
// 初始化
bool InitDuLinkList(DuLinkList &L) {
    L=new DuLNode;
    if (!L) return false;
    L->prior=L;
    L->next=L;
    return true;
}
// 按序查找
DuLNode *GetElem(DuLinkList L,int pos) {
    int i=1;
    DuLNode *p=L->next;
    while (p!=L&&i<pos) {
        p=p->next;
        i++;
    }
    if (p!=L&&i==pos) return p;
    else return NULL;
}
// 插入：位序pos插入元素e
bool DuLinkListInsert(DuLinkList &L,int pos,ElemType e) {
    DuLNode *p=L;
    int i=0;
    while (p->next!=L&&i<pos-1) {
        p=p->next;
        i++;
    }
    if (i==pos-1) {
        DuLNode *s=new DuLNode;
        s->data=e;
        s->next=p->next;
        s->prior=p;
        p->next->prior=s;
        p->next=s;
        return true;
    }
    return false;
}
// 插入：在p结点之后插入s
bool InsertNextDuLNode(DuLNode *p,DuLNode *s) {
    if (!p||!s) return false;
    s->next=p->next;
    p->next->prior=s;
    s->prior=p;
    p->next=s;
    return true;
}
// 删除：删除位序为pos的元素
bool DuListDelete(DuLinkList &L,int pos,ElemType &e) {
    DuLNode *p;
    if (!(p=GetElem(L,pos))) return false;
    p->prior->next=p->next;
    p->next->prior=p->prior;
    free(p);
    return true;
}
void PrintDuLinkList(DuLinkList L) {
    DuLNode *p =L->next;
    while (p!=L) {
        cout<<p->data<<" ";
        p=p->next;
    }
    cout<<endl;
}
int main() {
    DuLinkList L;
    InitDuLinkList(L);
    DuLinkListInsert(L,1,10);
    DuLinkListInsert(L,2,20);
    DuLinkListInsert(L,3,30);
    DuLinkListInsert(L,4,40);
    PrintDuLinkList(L);
    ElemType e;
    DuListDelete(L,2,e);
    PrintDuLinkList(L);
    return 0;
}