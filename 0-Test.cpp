/**
 * 测试用
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
int main() {
    char arr[]="123456";
    cout<<sizeof(arr)/sizeof(arr[0])<<endl;
    cout<<strlen(arr)<<endl;
}