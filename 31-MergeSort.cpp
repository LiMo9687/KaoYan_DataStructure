/**
 * 归并排序
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
// 全局辅助数组
ElemType *B=NULL;
// 归并：将A[low..mid](有序)和A[mid+1..high](有序)合并
void Merge(ElemType A[],int low,int mid,int high) {
    int i,j,k;
    // 拷贝A到B
    for (k=low;k<=high;k++) {
        B[k]=A[k];
    }
    for (i=low,j=mid+1,k=i;i<=mid&&j<=high;k++) {
        // 将较小的元素复制到A中，<=先复制mid之前的，保证稳定性
        if (B[i]<=B[j]) A[k]=B[i++];
        else A[k]=B[j++];
    }
    // 处理剩下的数据
    while (i<=mid) A[k++]=B[i++];
    while (j<=high) A[k++]=B[j++];
}
void MergeSort(ElemType A[],int low,int high) {
    if (low<high) {
        int mid=(low+high)/2;
        MergeSort(A,low,mid); // 左半部分归并排序
        MergeSort(A,mid+1,high); // 右半部分归并排序
        Merge(A,low,mid,high); // 归并
    }
}
int main() {
    int n = 8;
    // 测试归并排序
    int arr1[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};  // 0号位为哨兵
    B=new ElemType[n+1];
    MergeSort(arr1, 1,n);
    cout << "归并排序: ";
    for (int i = 1; i <= n; i++) cout << arr1[i] << " ";
    cout << endl;
    return 0;
}