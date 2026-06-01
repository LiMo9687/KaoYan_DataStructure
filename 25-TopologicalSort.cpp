/**
 * 拓扑排序
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXINT 32767 // 32767为signed short能表最大值
#define MVNum 100 // 最大顶点数
typedef char VerTexType; // 顶点类型
typedef int ArcType; // 边权值类型
// 边结点
typedef struct ArcNode {
    int adjvex; // 指向的顶点(下标)
    struct ArcNode *nextarc;
}ArcNode;
// 表头结点
typedef struct VNode {
    VerTexType data;
    ArcNode *firstarc;
}VNode,AdjList[MVNum];
typedef struct {
    AdjList vertices; // vertices 是 vertex 的复数形式
    int vexnum,arcnum;
}ALGraph;
int LocateVex(ALGraph G,VerTexType v) {
    for (int i=0;i<G.vexnum;i++) {
        if(G.vertices[i].data==v) {
            return i;
        }
    }
}
// 创建无向网UDN
bool CreateUDG(ALGraph &G) {
    cin>>G.vexnum>>G.arcnum;
    for (int i=0;i<G.vexnum;i++) {
        cin>>G.vertices[i].data;
        G.vertices[i].firstarc=NULL;
    }
    // i,j分别为对应节点v1,v2下标--v2t
    VerTexType v1,v2;
    int i,j;
    for (int k=0;k<G.arcnum;k++) {
        cin>>v1>>v2;
        i=LocateVex(G,v1);j=LocateVex(G,v2);
        // 使用前插法为下标为i的表结点添加新的邻接结点j
        ArcNode *p1=new ArcNode;
        p1->adjvex=j;
        p1->nextarc=G.vertices[i].firstarc;
        G.vertices[i].firstarc=p1;
        // 使用前插法为下标为j的表结点添加新的邻接结点i
        ArcNode *p2=new ArcNode;
        p2->adjvex=i;
        p2->nextarc=G.vertices[j].firstarc;
        G.vertices[j].firstarc=p2;
    }
    return true;
}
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
    StackNode *p=new StackNode;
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
bool TopologicalSort(ALGraph G) {
    LinkStack S;
    InitStack(S);
    // 结点度数组
    int indegree[MVNum]={0}; // 函数内不初始化是随机值！
    // 计算各点入度
    for (int i=0;i<G.vexnum;i++) {
        ArcNode *p=G.vertices[i].firstarc;
        while (p) {
            indegree[p->adjvex]++;
            p=p->nextarc;
        }
    }
    // 将入度等于0的点压入栈中
    for (int i=0;i<G.vexnum;i++) {
        if (indegree[i]==0) {
            Push(S,i);
        }
    }
    int count=0;
    // v用来存储从栈中取出的元素(结点下标)
    int v;
    while (!StackEmpty(S)) {
        Pop(S,v);
        cout<<G.vertices[v].data<<" ";
        count++;
        // 将所有由i指向的顶点的入度减1，并将入度为0的压入栈
        int t;
        for (ArcNode *p=G.vertices[v].firstarc;p;p=p->nextarc) {
            t=p->adjvex;
            if (!(--indegree[t])) {
                Push(S,t);
            }
        }
    }
    if (count<G.vexnum) return false; // 排序失败，有向图中有回路
    else return true; // 拓扑排序成功
}
int main() {
    ALGraph G;

    // 1. 初始化顶点数和边数
    G.vexnum = 5;
    G.arcnum = 5;

    // 2. 初始化表头结点的数据
    G.vertices[0].data = '0';
    G.vertices[1].data = '1';
    G.vertices[2].data = '2';
    G.vertices[3].data = '3';
    G.vertices[4].data = '4';

    // 初始化所有firstarc为NULL
    for(int i=0; i<G.vexnum; i++) {
        G.vertices[i].firstarc = NULL;
    }

    // 3. 手动构建邻接表（严格对应图片中的箭头方向）
    // 0 -> 1
    ArcNode *p0 = new ArcNode; p0->adjvex = 1; p0->nextarc = G.vertices[0].firstarc; G.vertices[0].firstarc = p0;
    // 1 -> 3
    ArcNode *p1 = new ArcNode; p1->adjvex = 3; p1->nextarc = G.vertices[1].firstarc; G.vertices[1].firstarc = p1;
    // 2 -> 3
    ArcNode *p2 = new ArcNode; p2->adjvex = 3; p2->nextarc = G.vertices[2].firstarc; G.vertices[2].firstarc = p2;
    // 2 -> 4
    ArcNode *p3 = new ArcNode; p3->adjvex = 4; p3->nextarc = G.vertices[2].firstarc; G.vertices[2].firstarc = p3;
    // 3 -> 4
    ArcNode *p4 = new ArcNode; p4->adjvex = 4; p4->nextarc = G.vertices[3].firstarc; G.vertices[3].firstarc = p4;

    // 4. 执行拓扑排序
    cout << "拓扑序列为: ";
    if (TopologicalSort(G)) {
        cout << endl << "排序成功！" << endl;
    } else {
        cout << endl << "图中存在环，拓扑排序失败。" << endl;
    }

    return 0;
}