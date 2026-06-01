/**
 * 单链表(带头节点)
 * @author LiMo9687
 */
#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct LNode {
    ElemType data;
    struct LNode *next;
}LNode,*LinkList;
// 初始化
bool InitList(LinkList &L) {
    L=new LNode;
    if (!L) return false;
    L->next=NULL;
    return true;
}
// 判空
bool ListEmpty(LinkList L) {
    return L->next==NULL?true:false;
}
// 求表长
int ListLength(LinkList L) {
    LNode *p=L->next;
    int len=0;
    while (p->next) {
        len++;
        p=p->next;
    }
    return len;
}
// 头插法建立单链表
void CreateList_HeadInsert(LinkList &L) {
    L=new LNode;
    L->next=NULL;
    LNode *p;
    ElemType x;
    cin>>x;
    while (x!=9687) {
        p=new LNode;
        p->data=x;
        p->next=L->next;
        L->next=p;
        cin>>x;
    }
}
// 尾插法建立单链表
void CreateList_TailInsert(LinkList &L) {
    L=new LNode;
    L->next=NULL;
    LNode *r=L;
    LNode *p;
    ElemType x;
    cin>>x;
    while (x!=9687) {
        p=new LNode;
        p->data=x;
        p->next=NULL;
        r->next=p;
        r=p;
        cin>>x;
    }
}
// 按值查找
LNode *LocateElem(LinkList L,ElemType e) {
    LNode *p=L;
    while (p->next) {
        p=p->next;
        if (p->data==e) {
            return p;
        }
    }
    return NULL;
}
// 按序查找
LNode *GetElem(LinkList L,int pos) {
    LNode *p=L;
    int i=0;
    while (p->next&&i<pos) {
        p=p->next;
        i++;
    }
    if (i==pos) return p;
    else return NULL;
}
// 插入：在位序pos的位置插入元素e
bool ListInsert(LinkList &L,int pos,ElemType e) {
    LNode *p=GetElem(L,pos-1);
    if (!p) return false;
    LNode* s=new LNode;
    s->data=e;
    s->next=p->next;
    p->next=s;
    return true;
}
// 插入：在节点p之前插入元素e
bool InsertPriorNode(LNode *p,ElemType e) {
    if (!p) return false;
    LNode* s=new LNode;
    // 逆天操作：s与p极限一换一
    s->next=p->next;
    p->next=s;
    s->data=p->data;
    p->data=e;
    return true;
}
// 删除：删除位序为pos的元素并用pos返回
bool ListDelete(LinkList &L,int pos,ElemType &e) {
    LNode *p= GetElem(L,pos-1);
    if (!p||!p->next) return false;
    LNode *q=p->next;
    e=q->data;
    p->next=q->next;
    free(q);
    return true;
}
// 删除：删除指定节点
bool DeleteNode(LNode *p) {
    if (!p||!p->next) return false;
    LNode *q=p->next;
    p->data=q->data;
    p->next=q->next;
    free(q);
    return true;
}
// 销毁
void DestroyList(LinkList &L) {
    LNode *p=L,*q;
    while (p) {
        q=p->next;
        free(p);
        p=q;
    }
    L=NULL;
}
void PrintList(LinkList L) {
    LNode *p=L;
    while (p->next) {
        p=p->next;
        cout<<p->data<<" ";
    }
    cout<<endl;
}
int main() {
    LinkList L;
    // 尾插法 输入 1 2 3 4 5 9687
    CreateList_TailInsert(L);
    PrintList(L);
    DestroyList(L);
    // 头插法 输入 1 2 3 4 5 9687
    CreateList_HeadInsert(L);
    PrintList(L);
    LNode *node=GetElem(L,3);
    if (node) cout<<node->data<<endl;
    ListInsert(L,2,99);
    PrintList(L);
    ElemType e;
    ListDelete(L,2,e);
    PrintList(L);
    return 0;
}