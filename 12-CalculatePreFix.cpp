/**
 * @author LiMo9687
 */
#include <cstring>
#include <iostream>
using namespace std;
typedef int ElemType;
#define MAXSIZE 100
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
float CalPreFix(char exp[]) {
    int expSize=strlen(exp);
    float s[MAXSIZE];
    int top=-1;
    for (int i= expSize-1 ;i>=0;i--) { // 从后向前扫描
        if ('0'<=exp[i]&&exp[i]<='9') {
            s[++top]=exp[i]-'0';
        }else {
            float opnd1,opnd2,result;
            char op;
            int flag;
            opnd1=s[top--]; // 先弹出左操作数
            opnd2=s[top--]; // 后弹出右操作数
            op=exp[i];
            flag=CalSub(opnd1,op,opnd2,result);
            if (flag==0) {
                cout<<"ERROR"<<endl;
                break;
            }
            s[++top]=result;
        }
    }
    return s[top];
}

int main() {
    char exp[]="+3*4*5+23";
    cout<<CalPreFix(exp)<<endl;
    return 0;
}