/**
 * 计数排序
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
// 计数排序(这里下标从0开始)
void CountSort(ElemType A[],ElemType B[],int n,int k) {
    int i,C[k];
    for (i=0;i<k;i++) C[i]=0; // 初始化计数数组
    for (i=0;i<n;i++) C[A[i]]=C[A[i]]+1; // 遍历输入数组，统计每个元素出现的次数
    for (i=1;i<k;i++) C[i]=C[i]+C[i-1]; // 前缀和数组，保存小于等于x的元素总数
    for (i=n-1;i>=0;i--) { // 从后向前遍历数组
        B[--C[A[i]]]=A[i];
    }
}
int main() {
    int n = 8;
    int k = 101;  // 元素范围 0~100

    int A[] = {49, 38, 65, 97, 76, 13, 27, 49};
    int B[8] = {0};

    CountSort(A, B, n, k);

    cout << "计数排序: ";
    for (int i = 0; i < n; i++) cout << B[i] << " ";
    cout << endl;

    return 0;
}