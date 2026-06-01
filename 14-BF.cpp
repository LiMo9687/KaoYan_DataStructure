/**
 * 串的模式匹配(BF暴力算法)
 * “绿茵是你的眼睛，白鸟是你的衣裙。十四行诗，美丽的诗篇是你的姓名。”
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
// BF算法：朴素模式匹配
int IndexBF(SString S,SString T) {
    int i=1,j=1;
    while (i<=S.length&&j<=T.length) {
        if (S.ch[i]==T.ch[j]) {
            i++;j++;
        }else {
            i=i-j+2;
            j=1;
        }
    }
    if (j>T.length) return i-T.length;
    else return 0;
}

int main() {
    SString S,T;
    StrAssign(S,"ababcabcacbab");
    StrAssign(T,"abcac");
    int pos=IndexBF(S,T);
    cout<<pos<<endl;
    return 0;
}