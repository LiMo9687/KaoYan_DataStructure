/**
 * 选择排序
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
// 简单选择排序
void SelectSort(ElemType A[],int n) {
    int tmp;
    // 需要进行n-1趟，每趟都选一个最小元素出来
    for (int i=1;i<n;i++) {
        int min=i;
        for (int j=i+1;j<=n;j++) {
            if (A[j]<A[min]) min=j;
        }
        if (min!=i) {
            // 交换当前元素与当前元素之后的最小元素
            tmp=A[i];
            A[i]=A[min];
            A[min]=tmp;
        }
    }
}
// 堆排序
// 大根堆调整：调整以k为根的子树为大根堆
void HeadAdjust(ElemType A[],int k,int len) {
    A[0]=A[k];
    for (int i=2*k;i<=len;i*=2) {
        if (i<len&&A[i]<A[i+1]) i++; // 如果有右孩子的话(当存在i+1时，即i+1<=len,i<=len-1,i<len)，选取较大的孩子
        if (A[0]>=A[i]) break; // 满足大根堆性质
        A[k]=A[i];
        k=i; // 继续向下调整
    }
    A[k]=A[0];
}
// 建立大根堆
void BuildMaxHeap(ElemType A[],int len) {
    for (int i=len/2;i>0;i--) // 从最后一个分支结点开始
        HeadAdjust(A,i,len);
}
void HeapSort(ElemType A[],int n) {
    int tmp;
    BuildMaxHeap(A,n); // 建堆
    for (int i=n;i>1;i--) {
        // 堆顶元素与末尾元素交换
        tmp=A[1];
        A[1]=A[i];
        A[i]=tmp;
        // 剩余元素重新调整
        HeadAdjust(A,1,i-1);
    }
}
int main() {
    int n = 8;

    // 测试简单选择排序
    int arr1[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};  // 0号位为哨兵
    SelectSort(arr1, n);
    cout << "简单选择排序: ";
    for (int i = 1; i <= n; i++) cout << arr1[i] << " ";
    cout << endl;

    // 测试堆排序
    int arr2[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    HeapSort(arr2, 8);
    cout << "堆排序: ";
    for (int i = 1; i <= n; i++) cout << arr2[i] << " ";
    cout << endl;
    return 0;
}