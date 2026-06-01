/**
 *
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
int CalSub(float opnd1,char op,float opnd2,float &result) {
    if (op=='+') {
        result=opnd1+opnd2;
        return 1;
    }else if (op=='-') {
        result=opnd1-opnd2;
        return 1;
    }else if (op=='*') {
        result=opnd1*opnd2;
        return 1;
    }else if (op=='/') {
        if (abs(opnd2)<=1e-5) return 0;
        result=opnd1/opnd2;
        return 1;
    }else {
        return 0;
    }
}
float CalInfix(char exp[]) {
    float s1[MAXSIZE]; // 结果栈
    int top1=-1;
    char s2[MAXSIZE]; // 运算符栈
    int top2=-1;
    int i=0;
    while (exp[i]!='\0') {
        if ('0'<=exp[i]&&exp[i]<='9') {
            s1[++top1]=exp[i]-'0';
            ++i;
        }else if (exp[i]=='(') {
            s2[++top2]='('; // 左括号直接入运算符栈
            ++i;
        }else if (exp[i]=='+'||
            exp[i]=='-'||
            exp[i]=='*'||
            exp[i]=='/') {
            if (top2==-1|| // 运算符栈栈顶为空
                s2[top2]=='('|| // 运算符栈栈顶为左括号
                getPriority(exp[i])>getPriority(s2[top2]) )  // 当前运算符优先级大于栈顶元素优先级
                {
                s2[++top2]=exp[i];
                ++i;
            }else {
                float opnd1,opnd2,result;
                char op;
                int flag;
                opnd2=s1[top1--]; // 先弹出右操作数
                opnd1=s1[top1--]; // 后弹出左操作数
                op=s2[top2--];
                flag=CalSub(opnd1,op,opnd2,result);
                if (flag==0) {
                    cout<<"ERROR"<<endl;
                    break;
                }
                s1[++top1]=result;
            }
        }
        else if (exp[i]==')') {
            while (s2[top2]!='(') {
                float opnd1,opnd2,result;
                char op;
                int flag;
                opnd2=s1[top1--]; // 先弹出右操作数
                opnd1=s1[top1--]; // 后弹出左操作数
                op=s2[top2--];
                flag=CalSub(opnd1,op,opnd2,result);
                if (flag==0) {
                    cout<<"ERROR"<<endl;
                    break;
                }
                s1[++top1]=result;
            }
            --top2;
            ++i;
        }
    }
    while (top2!=-1) {
        float opnd1,opnd2,result;
        char op;
        int flag;
        opnd2=s1[top1--]; // 先弹出右操作数
        opnd1=s1[top1--]; // 后弹出左操作数
        op=s2[top2--];
        flag=CalSub(opnd1,op,opnd2,result);
        if (flag==0) {
            cout<<"ERROR"<<endl;
            break;
        }
        s1[++top1]=result;
    }
    return s1[top1];
}
int main() {
    char exp[]="3+4*5*(2+3)";
    cout<<CalInfix(exp)<<endl;
    return 0;
}