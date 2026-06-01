/**
 * 中缀表达式转后缀表达式(栈)
 * 利用中缀表达式转后缀表达式来实现中缀表达式转前缀表达式
 * @author LiMo9687
 */

#include <algorithm>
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
void InFixToPostFix(char infix[],char resStack[],int &resTop) {
    char opStack[MAXSIZE];int opTop=-1;
    int i=0;
    while (infix[i]!='\0') {
        if ('0'<=infix[i]&&infix[i]<='9') {
            resStack[++resTop]=infix[i]; // 操作数直接入后缀表达式
            i++;
        }else if (infix[i]=='(') {
            opStack[++opTop]='('; // 左括号入运算符栈
            i++;
        }else if (infix[i]=='+'||
            infix[i]=='-'||
            infix[i]=='*'||
            infix[i]=='/') {
            if (opTop==-1|| // 运算符栈空
                opStack[opTop]=='('|| // 运算符栈栈顶为左括号
                getPriority(infix[i])>getPriority(opStack[opTop]))  // 当前运算符优先权大于运算符栈栈顶运算符的优先权
                {
                opStack[++opTop]=infix[i]; // 当前运算符入运算符栈
                i++;
            }else // 当前运算符优先权小于等于运算符栈栈顶优先权
                {
                resStack[++resTop]=opStack[opTop--]; // (依次)弹出运算符栈栈顶元素到后缀表达式
            }
            }
        else if (infix[i]==')') // 右括号直到遇到左括号时才停止将运算符栈中元素压入后缀表达式中
            {
            while (opStack[opTop]!='(')
                resStack[++resTop]=opStack[opTop--];
            --opTop;
            i++;
        }
    }
    while (opTop!=-1)
        resStack[++resTop]=opStack[opTop--];
}
void InFixToPreFix(char infix[],char resStack[],int &resTop) {
    // 1、将中缀表达式翻转
    int infixSize=strlen(infix);
    char *infixReverse=new char[infixSize+1];
    for (int i=0;i<infixSize;i++) {
        infixReverse[i]=infix[infixSize-1-i];
    }
    infixReverse[infixSize]='\0';
    // 2、将所有括号反转
    for (int i=0;i<infixSize;i++) {
        if (infixReverse[i]=='(') infixReverse[i]=')';
        else if (infixReverse[i]==')') infixReverse[i]='(';
    }
    // 3、将处理好的中缀表达式转化为后缀表达式得到前缀表达式(逆序)
    InFixToPostFix(infixReverse,resStack,resTop);
    // 4、再次翻转
    reverse(resStack, resStack + resTop + 1);
}
int main() {
    // 中缀转后缀
    // char infix[]="2*(3+5)+7/1-4";
    // char *resStack=new char[MAXSIZE];
    // int resTop=-1;
    // InFixToPostFix(infix,resStack,resTop);
    // for (int i = 0; i <=resTop; ++i) {
    //     cout<<resStack[i];
    // }
    // 中缀转前缀
    char infix[]="2*(3+5)+7/1-4";
    char *resStack=new char[MAXSIZE];
    int resTop=-1;
    InFixToPreFix(infix,resStack,resTop);
    for (int i = 0; i <=resTop; ++i) {
        cout<<resStack[i];
    }
    return 0;
}

