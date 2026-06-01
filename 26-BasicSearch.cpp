/**
 * 基本查找操作
 * 顺序查找/二分查找/分块查找(无)
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct {
    ElemType *elem; // 元素存储空间基址，0号单元留空
    int TableLen; // 表长
}SSTable;
// 初始化查找表
bool InitSStable(SSTable &ST,int len) {
    ST.elem=new ElemType[len+1]; // 因为0号元素留空，这样len各元素从[1..len]，最后一个元素的下标为len，总长度为len+1
    if (!ST.elem) return false;
    ST.TableLen=len;
    return true;
}
// 顺序查找(无哨兵)
int SearchSeq(SSTable ST,ElemType key) {
    int i;
    for (i=ST.TableLen;i>=1&&ST.elem[i]!=key;i--);
    return i; // 找到了返回i，未找到i=0
}
// 顺序查找(带哨兵) <sentinel, 哨兵>
int SearchSeqWithSentinel(SSTable ST,ElemType key) {
    ST.elem[0]=key;
    int i;
    for (i=ST.TableLen;ST.elem[i]!=key;i--);
    return i; // 找到返回i，未找到i=0(遇到哨兵)
}
// 二分查找/折半查找
int BinarySearch(SSTable ST,ElemType key) {
    int low=1,high=ST.TableLen,mid;
    while (low<=high) {
        mid=(low+high)/2; // (low+high)/2的下取整
        if (ST.elem[mid]==key) return mid;
        else if (ST.elem[mid]>key) high=mid-1;
        else low=mid+1;
    }
    return 0;
}
// 二分查找/折半查找的递归版本，从上述可以发现消除递归的方法不一定需要栈，还可以通过循环来消除递归
int BinarySearchRecursive(SSTable ST,ElemType key,int low,int high) {
    if (low>high) return 0;
    int mid=(low+high)/2;
    if (ST.elem[mid]==key) return mid;
    else if (ST.elem[mid]>key) return BinarySearchRecursive(ST,key,low,mid-1);
    else return BinarySearchRecursive(ST,key,mid+1,high);
}
int main() {
    SSTable ST;
    int n = 10;

    // 初始化查找表
    InitSStable(ST, n);

    // 填充数据（有序序列）
    int data[] = {0, 3, 7, 11, 18, 24, 35, 42, 56, 78};  // 0号留空，从1开始
    for (int i = 1; i <= n; i++) {
        ST.elem[i] = data[i];
    }

    cout << "查找表：";
    for (int i = 1; i <= n; i++) {
        cout << ST.elem[i] << " ";
    }
    cout << endl;

    // 测试顺序查找
    int key = 24;
    int pos = SearchSeq(ST, key);
    cout << "顺序查找 " << key << "：位置 " << pos << endl;

    // 测试带哨兵顺序查找
    pos = SearchSeqWithSentinel(ST, key);
    cout << "哨兵顺序查找 " << key << "：位置 " << pos << endl;

    // 测试二分查找
    pos = BinarySearch(ST, key);
    cout << "二分查找 " << key << "：位置 " << pos << endl;

    // 测试递归二分查找
    pos = BinarySearchRecursive(ST, key, 1, n);
    cout << "递归二分查找 " << key << "：位置 " << pos << endl;

    // 测试查找不存在的元素
    key = 50;
    pos = BinarySearch(ST, key);
    cout << "二分查找 " << key << "：位置 " << pos << " (未找到)" << endl;

    delete[] ST.elem;
    return 0;
}