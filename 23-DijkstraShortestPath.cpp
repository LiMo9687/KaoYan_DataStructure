/**
 * 最短路径算法Dijkstra
 * 最短路径问题：
 * - 单源最短路径
 *   - BFS算法（无权图）
 *   - Dijkstra算法（带权图、无权图）
 * - 各顶点间的最短路径
 *   - Floyd算法（带权图、无权图）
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
typedef struct {
    VerTexType vexs[MVNum];
    ArcType arcs[MVNum][MVNum];
    int vexnum,arcnum;
}AMGraph;
int LocateVex(AMGraph G,VerTexType v) {
    for (int i=0;i<G.vexnum;i++) {
        if (G.vexs[i]==v) return i;
    }
}
// 创建无向网
bool CreateUDN(AMGraph &G) {
    cin>>G.vexnum>>G.arcnum;
    for (int i=0;i<G.vexnum;i++) {
        cin>>G.vexs[i];
    }
    // 初始化邻接矩阵，边权置为最大值
    for (int i=0;i<G.vexnum;i++) {
        for (int j=0;j<G.vexnum;j++) {
            G.arcs[i][j]=MAXINT;
        }
    }
    // 构造邻接矩阵 (v1,v2,w)，i,j代表下表v1、v2在邻接矩阵中下标
    VerTexType v1,v2;
    int i,j;
    ArcType w;
    for (int k=0;k<G.arcnum;k++) {
        cin>>v1>>v2>>w;
        i=LocateVex(G,v1);j=LocateVex(G,v2);
        G.arcs[i][j]=w;
        G.arcs[j][i]=w;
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
int dist[MVNum]; // 从源点start到当前结点i的最短距离
int path[MVNum]; // 最短路径上结点i的前驱
bool final[MVNum]; // final[i]=true表示已确定的最短路径
void Dijkstra(AMGraph G,int start) {
    // 初始化
    for (int i=0;i<G.vexnum;i++) {
        dist[i]=G.arcs[start][i];
        path[i]=(G.arcs[start][i]<MAXINT?start:-1);
        final[i]=false;
    }
    dist[start]=0;
    final[start]=true;
    for (int i=1;i<G.vexnum;i++) {
        int min=MAXINT,k=-1;
        // 找出目前能到到的最近的点
        for (int j=0;j<G.vexnum;j++) {
            if (!final[j]&&dist[j]<min) {
                min=dist[j];
                k=j;
            }
        }
        if (k==-1) break; // 剩余不可达
        final[k]=true;
        for (int j=0;j<G.vexnum;j++) {
            if (!final[j]&&dist[k]+G.arcs[k][j]<dist[j]) {
                dist[j]=dist[k]+G.arcs[k][j];
                path[j]=k;
            }
        }
    }
}
int main() {
    AMGraph G;
    G.vexnum = 6;
    G.arcnum = 8;

    // 顶点：A B C D E F
    char vertices[] = {'A', 'B', 'C', 'D', 'E', 'F'};
    for (int i = 0; i < G.vexnum; i++) {
        G.vexs[i] = vertices[i];
    }

    // 初始化邻接矩阵
    for (int i = 0; i < G.vexnum; i++) {
        for (int j = 0; j < G.vexnum; j++) {
            G.arcs[i][j] = MAXINT;
        }
    }

    // 添加边（无向带权图）
    // A-B(2), A-C(3), B-D(4), B-E(5), C-E(6), D-F(7), E-F(8), D-E(9)
    G.arcs[0][1] = 2; G.arcs[1][0] = 2;
    G.arcs[0][2] = 3; G.arcs[2][0] = 3;
    G.arcs[1][3] = 4; G.arcs[3][1] = 4;
    G.arcs[1][4] = 5; G.arcs[4][1] = 5;
    G.arcs[2][4] = 6; G.arcs[4][2] = 6;
    G.arcs[3][5] = 7; G.arcs[5][3] = 7;
    G.arcs[4][5] = 8; G.arcs[5][4] = 8;
    G.arcs[3][4] = 9; G.arcs[4][3] = 9;

    Dijkstra(G, 0);  // 从A(下标0)出发

    // 输出结果
    cout << "从A到各顶点的最短距离：" << endl;
    for (int i = 0; i < G.vexnum; i++) {
        cout << G.vexs[i] << ": ";
        if (dist[i] == MAXINT) cout << "∞";
        else cout << dist[i];
        cout << endl;
    }

    return 0;
}