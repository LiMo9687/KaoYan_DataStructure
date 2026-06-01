/**
 * 邻接表图ALGraph
 * 邻接表包含：表头结点VNode和边结点ArcNode
 * vertex -> pl. vertices
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef char ElemType;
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
// BFS
// 定义一个队列结点，包括数据域和指针域
typedef struct QNode {
    int data;
    struct QNode *next;
}QNode,*QueuePtr;
typedef struct {
    QueuePtr front; // 头指针
    QueuePtr rear; // 尾指针
}LinkQueue;
void InitQueue(LinkQueue &Q) {
    Q.front=Q.rear=new QNode;
    Q.front->next=NULL;
}
bool QueueEmpty(LinkQueue Q) {
    return Q.front==Q.rear;
}
bool EnQueue(LinkQueue &Q,int e) {
    QNode *p=new QNode;
    p->data=e;
    p->next=NULL;
    Q.rear->next=p;
    Q.rear=p;
    return true;
}
bool DeQueue(LinkQueue &Q,int &e) {
    if (QueueEmpty(Q)) return false;
    QNode *p=Q.front->next;
    e=p->data;
    Q.front->next=p->next;
    if (Q.rear==p) Q.rear=Q.front; // 如果p结点是尾指针指向的结点的话，不是要删除p结点吗，如果删除了尾指针就会成野指针，同时这是p是最后一个结点，删除之后队列为空，将尾指针指向头指针指向的位置
    free(p);
    return true;
}
// i为当前结点的下标
bool visit[MVNum];
void BFS(ALGraph G,int i) {
    // 初始化队列
    LinkQueue Q;
    InitQueue(Q);
    // 队列元素出队的备用元素
    int v;
    // 存储遍历到的结点下标的临时元素
    int t;
    cout<<G.vertices[i].data<<" ";
    visit[i]=true;
    EnQueue(Q,i);
    while (!QueueEmpty(Q)) {
        DeQueue(Q,v);
        for (ArcNode *p=G.vertices[v].firstarc;p;p=p->nextarc) {
            t=p->adjvex;
            if (!visit[t]) {
                cout<<G.vertices[t].data<<" ";
                visit[t]=true;
                EnQueue(Q,t);
            }
        }
    }
}
void BFSTraverse(ALGraph G) {
    for (int i=0;i<G.vexnum;i++) visit[i]=false;
    for (int i=0;i<G.vexnum;i++) {
        if (!visit[i]) BFS(G,i);
    }
}
// DFS
void DFS(ALGraph G,int i) {
    cout<<G.vertices[i].data<<" ";
    visit[i]=true;
    // 存储遍历到的结点下标的临时元素
    int t;
    for (ArcNode *p=G.vertices[i].firstarc;p;p=p->nextarc) {
        t=p->adjvex;
        if (!visit[t]) {
            DFS(G,t);
        }
    }
}
void DFSTraverse(ALGraph G) {
    for (int i=0;i<G.vexnum;i++) visit[i]=false;
    for (int i =0;i<G.vexnum;i++) {
        if (!visit[i]) DFS(G,i);
    }
}
int main() {
    // 预置测试数据：6个顶点，8条边
    ALGraph G;
    G.vexnum = 6;
    G.arcnum = 8;

    // 顶点：A B C D E F
    char vertices[] = {'A', 'B', 'C', 'D', 'E', 'F'};
    for (int i = 0; i < G.vexnum; i++) {
        G.vertices[i].data = vertices[i];
        G.vertices[i].firstarc = NULL;
    }

    // 边：(A,B) (A,C) (B,D) (B,E) (C,E) (D,F) (E,F) (D,E)
    int edges[][2] = {{0,1}, {0,2}, {1,3}, {1,4}, {2,4}, {3,5}, {4,5}, {3,4}};

    for (int k = 0; k < 8; k++) {
        int i = edges[k][0], j = edges[k][1];

        ArcNode *p1 = new ArcNode;
        p1->adjvex = j;
        p1->nextarc = G.vertices[i].firstarc;
        G.vertices[i].firstarc = p1;

        ArcNode *p2 = new ArcNode;
        p2->adjvex = i;
        p2->nextarc = G.vertices[j].firstarc;
        G.vertices[j].firstarc = p2;
    }

    // 显示邻接表
    cout << "邻接表：" << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << G.vertices[i].data << " -> ";
        ArcNode *p = G.vertices[i].firstarc;
        while (p) {
            cout << G.vertices[p->adjvex].data << " ";
            p = p->nextarc;
        }
        cout << endl;
    }

    // 遍历
    cout << "\nBFS: ";
    BFSTraverse(G);
    cout << "\nDFS: ";
    DFSTraverse(G);
    cout << endl;

    return 0;
}