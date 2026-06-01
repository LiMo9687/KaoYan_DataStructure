/**
 * 中缀表达式转前缀表达式
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXSIZE 100
int getPriority(char op) {
    switch (op) {
        case '*':case '/': return 2;
        case '+':case '-': return 1;
        default: return 0;
    }
}
void InFixToPreFix(char infix[],char resStack[],int &resTop) {
    int infixSize=strlen(infix);
    char opStack[MAXSIZE];
    int opTop=-1;
    int i=infixSize-1;
    while (i>=0) {
        if ('0'<=infix[i]&&infix[i]<='9') {
            resStack[++resTop]=infix[i];
            --i;
        }else if (infix[i]==')') {
            opStack[++opTop]=infix[i];
            --i;
        }else if (infix[i]=='+'||
            infix[i]=='-'||
            infix[i]=='*'||
            infix[i]=='/') {
            if (opTop==-1||
                opStack[opTop]==')'||
                getPriority(infix[i])>=getPriority(opStack[opTop])) {
                opStack[++opTop]=infix[i];
                --i;
            }else {
                resStack[++resTop]=opStack[opTop--];
            }
            }else if (infix[i]=='(') {
                while (opStack[opTop]!=')')
                    resStack[++resTop]=opStack[opTop--];
                --opTop;
                --i;
            }
    }
    while (opTop!=-1) {
        resStack[++resTop]=opStack[opTop--];
    }
}
int main() {
    // 中缀转前缀
    char infix[]="2*(3+5)+7/1-4";
    char *resStack=new char[MAXSIZE];
    int resTop=-1;
    InFixToPreFix(infix,resStack,resTop);
    for (int i = resTop; i >=0; --i) {
        cout<<resStack[i];
    }
    return 0;
}