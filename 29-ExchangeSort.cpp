/**
 * 两种交换排序：冒泡排序、快速排序
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
// 冒泡排序
void BubbleSort(ElemType A[],int n) {
    ElemType tmp;
    // n个元素需要进行n-1趟排序
    for (int i=1;i<n;i++) {
        int flag=false;
        for (int j=n;j>i;j--) {
            // 如果前面的元素大于相邻的后面的元素则交换
            if (A[j-1]>A[j]) {
                tmp=A[j];
                A[j]=A[j-1];
                A[j-1]=tmp;
                flag=true;
            }
        }
        // 如果当前一趟没有交换的话则已经有序
        if (!flag) return;
    }
}
// 快速排序
int Partition(ElemType A[],int low,int high) {
    // 将第一个元素作为枢纽
    ElemType pivot=A[low];
    while (low<high) {
        while (low<high&&A[high]>=pivot) --high;
        A[low]=A[high];
        while (low<high&&A&&A[low]<=pivot) ++low;
        A[high]=A[low];
    }
    A[low]=pivot;
    return low;
}
void QuickSort(ElemType A[],int low,int high) {
    if (low<high) {
        int pivotpos=Partition(A,low,high);
        QuickSort(A,low,pivotpos-1);
        QuickSort(A,pivotpos+1,high);
    }
}

int main() {
    int n = 8;

    // 测试冒泡排序
    int arr1[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};  // 0号位为哨兵
    BubbleSort(arr1, n);
    cout << "冒泡排序: ";
    for (int i = 1; i <= n; i++) cout << arr1[i] << " ";
    cout << endl;

    // 测试快速排序
    int arr2[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    QuickSort(arr2, 1,8);
    cout << "快速排序: ";
    for (int i = 1; i <= n; i++) cout << arr2[i] << " ";
    cout << endl;
    return 0;
}