/**
 * 并查集
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef char ElemType;
#define MAXSIZE 100
int UFSets[MAXSIZE];
// 初始化：每个元素各自成一个元素集合
void Initial(int S[]) {
    for (int i=0;i<MAXSIZE;i++) {
        S[i]=-1;
    }
}
// Find操作：在并查集中查找并返回包含元素x的树的根(找根)
int Find(int S[],int x) {
    while (S[x]>=0)
        x=S[x];
    return x;
}
// Union操作：合并两个不相交子集合的操作
void Union(int S[],int Root1,int Root2) {
    if (Root1==Root2) return;
    S[Root2]=Root1;
}
// 改进的Find操作：找根+路径压缩
int FindNew(int S[],int x) {
    int root=x;
    // 找到x的根root
    while (S[root]>=0)
        root=S[root];
    // 压缩路径：将x结点与其根结点之间所有结点都挂在根节点下面
    /** x依次从x向上找，x..x的父节点..x的爷结点..root结点
     * 对于root结点肯定是跳出循环不会执行的，从x到root结点之前的操作如下
     * 例如当前遍历到i结点，则t为i结点的父节点，将i结点的父节点置为root结点，将i结点的父节点置为i进行下一轮次的循环
     */
    while (x!=root) {
        // 找到x的父节点t
        int t=S[x];
        // 将x的直接挂到root结点下面
        S[x]=root;
        // 进行下一次循环用的
        x=t;
    }
    return root;
}
// 改进的Union操作：小树并入大树(结点)
void UnionNew(int S[],int Root1,int Root2) {
    if (Root1==Root2) return;
    // S[Root]为复数，S[Root1]小，负的多，结点更多，是大树？将S[Root2]并入S[Root1]，S[Root1]的结点数增加S[Root2]的结点数
    if (S[Root2]>S[Root1]) {
        S[Root1]+=S[Root2];
        S[Root2]=Root1;
    }else {
        S[Root2]+=S[Root1];
        S[Root1]=Root2;
    }
}
int main() {
    cout << "========== 并查集基本操作测试 ==========" << endl;

    // 初始化并查集
    int S[MAXSIZE];
    Initial(S);

    // 测试1：初始状态
    cout << "测试1：初始状态（每个元素各自成一个集合）" << endl;
    cout << "S[0]到S[9]的值：";
    for (int i = 0; i < 10; i++) {
        cout << S[i] << " ";
    }
    cout << "(全部为-1，表示每个元素都是独立的根)" << endl;
    cout << endl;

    // 测试2：基本Union操作
    cout << "测试2：基本Union操作" << endl;
    cout << "合并元素0和1：Union(S, 0, 1)" << endl;
    Union(S, 0, 1);
    cout << "合并元素2和3：Union(S, 2, 3)" << endl;
    Union(S, 2, 3);
    cout << "合并元素4和5：Union(S, 4, 5)" << endl;
    Union(S, 4, 5);
    cout << "合并元素6和7：Union(S, 6, 7)" << endl;
    Union(S, 6, 7);
    cout << "合并元素8和9：Union(S, 8, 9)" << endl;
    Union(S, 8, 9);

    cout << "当前集合状态（父节点表示）：" << endl;
    cout << "元素: ";
    for (int i = 0; i < 10; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 10; i++) cout << S[i] << " ";
    cout << endl;
    cout << "形成的集合：{0,1}, {2,3}, {4,5}, {6,7}, {8,9}" << endl;
    cout << endl;

    // 测试3：查找操作
    cout << "测试3：Find操作" << endl;
    cout << "元素0的根: " << Find(S, 0) << endl;
    cout << "元素1的根: " << Find(S, 1) << endl;
    cout << "元素2的根: " << Find(S, 2) << endl;
    cout << "元素5的根: " << Find(S, 5) << endl;
    cout << "元素9的根: " << Find(S, 9) << endl;
    cout << endl;

    // 测试4：合并更大的集合
    cout << "测试4：合并更大的集合" << endl;
    cout << "合并集合{0,1}和{2,3}：Union(S, Find(S,0), Find(S,2))" << endl;
    Union(S, Find(S, 0), Find(S, 2));
    cout << "合并集合{4,5}和{6,7}：Union(S, Find(S,4), Find(S,6))" << endl;
    Union(S, Find(S, 4), Find(S, 6));

    cout << "当前集合状态：" << endl;
    cout << "元素: ";
    for (int i = 0; i < 10; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 10; i++) cout << S[i] << " ";
    cout << endl;
    cout << "形成的集合：{0,1,2,3}, {4,5,6,7}, {8,9}" << endl;
    cout << endl;

    // 测试5：判断元素是否在同一集合
    cout << "测试5：判断元素是否在同一集合" << endl;
    cout << "元素0和3是否在同一集合？" << (Find(S, 0) == Find(S, 3) ? "是" : "否") << endl;
    cout << "元素0和4是否在同一集合？" << (Find(S, 0) == Find(S, 4) ? "是" : "否") << endl;
    cout << "元素5和7是否在同一集合？" << (Find(S, 5) == Find(S, 7) ? "是" : "否") << endl;
    cout << "元素1和8是否在同一集合？" << (Find(S, 1) == Find(S, 8) ? "是" : "否") << endl;
    cout << endl;

    // 测试6：改进的Union操作（小树并入大树）
    cout << "========== 改进的Union操作测试 ==========" << endl;
    int S2[MAXSIZE];
    Initial(S2);

    cout << "测试6：使用UnionNew（小树并入大树）" << endl;
    cout << "创建集合：{0,1}, {2,3,4}, {5,6,7,8,9}" << endl;

    // 创建集合{0,1}
    UnionNew(S2, 0, 1);
    cout << "合并0和1后，S2[0]=" << S2[0] << "（绝对值表示集合大小）" << endl;

    // 创建集合{2,3,4}
    UnionNew(S2, 2, 3);
    UnionNew(S2, FindNew(S2, 2), 4);
    cout << "合并2,3,4后，S2[2]=" << S2[2] << "（绝对值表示集合大小）" << endl;

    // 创建集合{5,6,7,8,9}
    UnionNew(S2, 5, 6);
    UnionNew(S2, FindNew(S2, 5), 7);
    UnionNew(S2, FindNew(S2, 5), 8);
    UnionNew(S2, FindNew(S2, 5), 9);
    cout << "合并5,6,7,8,9后，S2[5]=" << S2[5] << "（绝对值表示集合大小）" << endl;

    cout << "当前集合状态：" << endl;
    cout << "元素: ";
    for (int i = 0; i < 10; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 10; i++) cout << S2[i] << " ";
    cout << endl;
    cout << endl;

    // 测试7：将小集合并入大集合
    cout << "测试7：将小集合{0,1}并入大集合{5,6,7,8,9}" << endl;
    UnionNew(S2, FindNew(S2, 0), FindNew(S2, 5));
    cout << "合并后，根节点S2[" << FindNew(S2, 0) << "]=" << S2[FindNew(S2, 0)] << "（绝对值表示集合大小）" << endl;
    cout << "元素: ";
    for (int i = 0; i < 10; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 10; i++) cout << S2[i] << " ";
    cout << endl;
    cout << endl;

    // 测试8：路径压缩效果
    cout << "========== 路径压缩测试 ==========" << endl;
    int S3[MAXSIZE];
    Initial(S3);

    // 创建一个链状结构
    cout << "测试8：创建链状结构" << endl;
    cout << "依次合并：0-1, 0-2, 0-3, 0-4" << endl;
    Union(S3, 0, 1);
    Union(S3, 0, 2);
    Union(S3, 0, 3);
    Union(S3, 0, 4);

    cout << "链状结构的父节点表示：" << endl;
    cout << "元素: ";
    for (int i = 0; i < 5; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 5; i++) cout << S3[i] << " ";
    cout << endl;
    cout << "（可以看到形成了链：4->3->2->1->0）" << endl;
    cout << endl;

    // 使用FindNew进行路径压缩
    cout << "使用FindNew查找元素4的根（触发路径压缩）..." << endl;
    int root = FindNew(S3, 4);
    cout << "元素4的根: " << root << endl;

    cout << "路径压缩后的父节点表示：" << endl;
    cout << "元素: ";
    for (int i = 0; i < 5; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 5; i++) cout << S3[i] << " ";
    cout << endl;
    cout << "（可以看到4,3,2,1都直接指向根0）" << endl;
    cout << endl;

    // 测试9：大规模测试
    cout << "========== 大规模测试 ==========" << endl;
    cout << "测试9：合并0-9所有元素为一个集合" << endl;
    int S4[MAXSIZE];
    Initial(S4);

    for (int i = 1; i < 10; i++) {
        UnionNew(S4, FindNew(S4, 0), FindNew(S4, i));
    }

    cout << "最终集合状态：" << endl;
    cout << "元素: ";
    for (int i = 0; i < 10; i++) cout << i << " ";
    cout << endl;
    cout << "父节点: ";
    for (int i = 0; i < 10; i++) cout << S4[i] << " ";
    cout << endl;
    cout << "根节点S4[0]=" << S4[0] << "（绝对值10表示包含10个元素）" << endl;
    cout << endl;

    // 测试10：判断连通性
    cout << "========== 连通性测试 ==========" << endl;
    cout << "测试10：判断所有元素是否都在同一集合" << endl;
    bool allConnected = true;
    int root0 = FindNew(S4, 0);
    for (int i = 1; i < 10; i++) {
        if (FindNew(S4, i) != root0) {
            allConnected = false;
            break;
        }
    }
    cout << "所有元素是否连通？" << (allConnected ? "是" : "否") << endl;

    cout << "\n========== 测试完成 ==========" << endl;

    return 0;
}