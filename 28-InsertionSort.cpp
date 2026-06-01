/**
 * 三种插入排序：直接插入排序、折半插入排序、希尔排序
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
// 直接插入排序(带哨兵)
void InsertSort(ElemType A[],int n) {
    int i,j;
    for (i=2;i<=n;i++) {
        if (A[i]<A[i-1]) { // 若当前值小于前面的值，当前值的下标为i
            A[0]=A[i];
            for (j=i-1;A[0]<A[j];j--) { // 如果前面的值下标为j大于下标为i的值，依次向后挪动
                A[j+1]=A[j];
            } // 当下标为i的值大于等于下标为j的值时结束循环，此时下标为j+1的位置是空的，位置应该让给下标为i的值，此时在A[0]
            A[j+1]=A[0];
        }
    }
}
// 折半插入排序(带哨兵)
void BInsertSort(ElemType A[],int n) {
    int i,j,low,high,mid;
    for (i=2;i<=n;i++) {
        A[0]=A[i];
        low=1;high=i-1;
        while (low<=high) {
            mid=(low+high)/2;
            if (A[mid]>A[0]) high=mid-1;
            else low=mid+1;
        }
        for (j=i-1;j>=high+1;j--) {
            A[j+1]=A[j];
        }
        A[high+1]=A[0];
    }
}
// 希尔排序(Shell Sort)
void ShellSort(ElemType A[],int n) {
    int dk,i,j;
    // 增量序列 dk=n/2 n/4 ... 1
    for (dk=n/2;dk>=1;dk/=2) {
        for (i=dk+1;i<=n;i++) {
            // 当前元素i与增量dk为基准的上一个元素i-dk比较，如果A[i]<A[i-dk]的话就应该把A[i]向前挪
            if (A[i]<A[i-dk]) {
                // 将A[i]放置到A[0]处
                A[0]=A[i];
                // 从i-dk开始向前寻找，直到找到一个j使得A[j]>=A[i]，将j之后的元素都向后挪动，例如将A[j+dk]挪动到A[j+2dk],再将A[0]挪到A[j+dk]
                for (j=i-dk;j>0&&A[0]<A[j];j-=dk) {
                    A[j+dk]=A[j];
                }
                A[j+dk]=A[0];
            }
        }
    }
}
int main() {
    int n = 8;

    // 测试直接插入排序
    int arr1[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};  // 0号位为哨兵
    InsertSort(arr1, n);
    cout << "直接插入排序: ";
    for (int i = 1; i <= n; i++) cout << arr1[i] << " ";
    cout << endl;

    // 测试折半插入排序
    int arr2[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    BInsertSort(arr2, n);
    cout << "折半插入排序: ";
    for (int i = 1; i <= n; i++) cout << arr2[i] << " ";
    cout << endl;

    // 测试希尔排序
    int arr3[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    ShellSort(arr3, n);
    cout << "希尔排序:     ";
    for (int i = 1; i <= n; i++) cout << arr3[i] << " ";
    cout << endl;

    return 0;
}