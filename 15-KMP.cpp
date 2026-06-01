/**
 * 串的模式匹配(KMP算法)
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXLEN 255
typedef struct {
    char ch[MAXLEN]; // 从1开始存储，[1...MAXLEN-1]
    int length; // 最大长度为254，即MAXLEN-1
}SString;
// 字符串构造
void StrAssign(SString &T,const char *chars) {
    int len=strlen(chars);
    T.length=(len>MAXLEN-1)?MAXLEN-1:len;
    for (int i=0;i<T.length;i++) {
        T.ch[i+1]=chars[i];
    }
}
// 打印SString
void StrPrint(SString S) {
    for (int i=1;i<=S.length;i++) {
        cout<<S.ch[i]<<" ";
    }
    cout<<endl;
}
// 求next数组
// 图解视频：https://www.bilibili.com/video/BV16X4y137qw
void GetNext(SString T,int next[]) {
    int i=1,j=0;
    next[1]=0;
    while (i<T.length) {
        if (j==0||T.ch[i]==T.ch[j]) {
            i++;j++;
            next[i]=j;
        }else {
            j=next[j];
        }
    }
}
// KMP算法
int IndexKMP(SString S,SString T,int next[]) {
    int i=1,j=1;
    while (i<=S.length&&j<=T.length) {
        if (j==0||S.ch[i]==T.ch[j]) {
            i++;j++;
        }else {
            j=next[j];
        }
    }
    if (j>T.length) return i-T.length;
    else return 0;
}
// 求nextval数组，对next的优化
void GetNextVal(SString T,int next[],int nextval[]) {
    nextval[1]=0;
    for (int j=2;j<=T.length;j++) {
        if (T.ch[j]==T.ch[next[j]])
            nextval[j]=nextval[next[j]];
        else
            nextval[j]=next[j];
    }
}
int main() {
    SString S,T;
    StrAssign(S,"ababcabcacbab");
    StrAssign(T,"abcac");
    int next[6]={0};
    GetNext(T,next);
    for (int i=1;i<=5;i++) {
        cout<<next[i]<<" ";
    }
    cout<<endl;
    cout<<IndexKMP(S,T,next)<<endl;

    SString S1,T1;
    StrAssign(S1,"aaabaaaab");
    StrAssign(T1,"aaaab");
    int next1[6]={0};
    int nextVal[6]={0};
    GetNext(T1,next1);
    GetNextVal(T1,next1,nextVal);
    for (int i=1;i<=5;i++) {
        cout<<next1[i]<<" ";
    }
    cout<<endl;
    for (int i=1;i<=5;i++) {
        cout<<nextVal[i]<<" ";
    }
    cout<<endl;
    cout<<IndexKMP(S1,T1,nextVal)<<endl;
    return 0;
}