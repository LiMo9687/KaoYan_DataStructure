/**
 * 邻接矩阵图AMGraph
 * ==============
 * 图论名词术语
 * Vertex/Node 顶点/结点
 * Edge 边
 * Arc/Directed Edge 弧/有向边
 * Vertex Set/Nodes 顶点集 V(G)
 * Edge Set/Arcs 边集E(G)
 * Undirected Graph 无向图
 * Directed Graph 有向图 -> Directed Acyclic  Graph 有向无环图(DAG)
 * Complete Graph 完全图
 * Sparse Graph 稀疏图
 * Dense Graph 稠密图
 * Subgraph 子图
 * Spanning Subgraph生成子图
 * In-Degree 入度
 * Out-Degree 出度
 * Spanning Tree 生成树
 * Spanning Forest 生成森林
 * Minimum Spanning Tree 最小生成树（MST）
 * Adjacency Matrix 邻接矩阵 -> AMGraph(Adjacency Matrix Graph) 邻接矩阵图
 * Adjacency List 邻接表 -> ALGraph(Adjacency List Graph) 邻接表图
 * Orthogonal List/Cross Linked List 十字链表
 * Adjacency Multilist 邻接多重表
 * Activity On Vertex Network AOV网
 * Activity On Edge Network AOE网
 * Critical Path 关键路径
 * Topological Sort 拓扑排序
 * Depth First Search DFS
 * Breadth First Search BFS
 * Prim算法、Kruskal算法、Dijkstra算法、Floyd算法
 * ==============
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
// i为当前结点的下标
bool visit[MVNum];
void BFS(AMGraph G,int i) {
    // 初始化队列
    LinkQueue Q;
    InitQueue(Q);
    // 队列元素出队的备用元素
    int v;
    // 访问当前结点
    cout<<G.vexs[i]<<" ";
    visit[i]=true;
    EnQueue(Q,i);
    while (!QueueEmpty(Q)) {
        DeQueue(Q,v);
        for (int j=0;j<G.vexnum;j++) {
            if (!visit[j]&&G.arcs[v][j]!=MAXINT) {
                cout<<G.vexs[j]<<" ";
                visit[j]=true;
                EnQueue(Q,j);
            }
        }
    }
}
void BFSTraverse(AMGraph G) {
    for (int i=0;i<G.vexnum;i++) visit[i]=false;
    for (int i=0;i<G.vexnum;i++) {
        if (!visit[i]) BFS(G,i);
    }
}
// DFS
void DFS(AMGraph G,int i) {
    // 访问当前结点
    cout<<G.vexs[i]<<" ";
    visit[i]=true;
    for (int j=0;j<G.vexnum;j++) {
        if (!visit[j]&&G.arcs[i][j]!=MAXINT) {
            DFS(G,j);
        }
    }
}
void DFSTraverse(AMGraph G) {
    for (int i=0;i<G.vexnum;i++) visit[i]=false;
    for (int i =0;i<G.vexnum;i++) {
        if (!visit[i]) DFS(G,i);
    }
}
int main() {
    cout << "========== 邻接矩阵图(AMGraph)测试 ==========" << endl;

    // 预置测试数据
    // 图结构：
    //     A
    //    / \
    //   B   C
    //   |\  |
    //   | \ |
    //   D--E
    //    \ |
    //     F

    AMGraph G;
    G.vexnum = 6;
    G.arcnum = 8;

    // 顶点信息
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

    // 添加边（无向图）
    // A-B(2), A-C(3), B-D(4), B-E(5), C-E(6), D-F(7), E-F(8), D-E(9)
    G.arcs[0][1] = 2; G.arcs[1][0] = 2;  // A-B
    G.arcs[0][2] = 3; G.arcs[2][0] = 3;  // A-C
    G.arcs[1][3] = 4; G.arcs[3][1] = 4;  // B-D
    G.arcs[1][4] = 5; G.arcs[4][1] = 5;  // B-E
    G.arcs[2][4] = 6; G.arcs[4][2] = 6;  // C-E
    G.arcs[3][5] = 7; G.arcs[5][3] = 7;  // D-F
    G.arcs[4][5] = 8; G.arcs[5][4] = 8;  // E-F
    G.arcs[3][4] = 9; G.arcs[4][3] = 9;  // D-E

    // 显示图的邻接矩阵
    cout << "\n图的邻接矩阵：" << endl;
    cout << "   ";
    for (int i = 0; i < G.vexnum; i++) {
        cout << G.vexs[i] << "  ";
    }
    cout << endl;

    for (int i = 0; i < G.vexnum; i++) {
        cout << G.vexs[i] << " ";
        for (int j = 0; j < G.vexnum; j++) {
            if (G.arcs[i][j] == MAXINT) {
                cout << "∞ ";
            } else {
                cout << G.arcs[i][j] << " ";
            }
        }
        cout << endl;
    }

    // BFS遍历
    cout << "\nBFS遍历结果：";
    BFSTraverse(G);
    cout << endl;

    // DFS遍历
    cout << "DFS遍历结果：";
    DFSTraverse(G);
    cout << endl;

    cout << "\n========== 测试完成 ==========" << endl;

    return 0;
}