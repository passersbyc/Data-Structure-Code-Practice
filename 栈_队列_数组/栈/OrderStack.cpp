#include<iostream>
using namespace std;
#define MaxSize 50
typedef int Elemtype;

typedef struct{
    int top;
    Elemtype data[MaxSize];
}SqStack;

void InitStack(SqStack& S){
    S.top=-1;
}

bool isEmpty(SqStack S){
    return S.top==-1;
    //假如S.top=0;老头来找麻烦。
}

bool Push(SqStack& S,Elemtype e){
    if(S.top==MaxSize-1) return false;
    S.data[++S.top]=e;
    return true;
    /*
    if(S.top==MaxSize) return false;
    S.data[S.top++]=e;
    return true;
    */
}

/*
S.top=-1 -> S.data[S.top] == a[i]    ->符合直觉

S.top= 0 -> S.data[S.top] == a[i+1]  ->不符直觉
*/

bool Pop(SqStack& S,Elemtype& e){
    if(S.top==-1) return false;
    e=S.data[S.top--];
    return true;
    /*
    if(S.top==0) return false;
    e=S.data[--S.top];
    return true; 
    */
}

bool getTopElem(SqStack S ,Elemtype& e){
    if(S.top==-1) return false;
    e=S.data[S.top];
    return true;
}

int Length(SqStack S){
    return S.top+1;
    //return S.top;
}

int main() {
    SqStack S;
    InitStack(S);
    
    cout << "初始化后，栈是否为空: " << (isEmpty(S) ? "是" : "否") << endl;
    
    cout << "压入元素: 10, 20, 30" << endl;
    Push(S, 10);
    Push(S, 20);
    Push(S, 30);
    
    cout << "当前栈长: " << Length(S) << endl;
    
    Elemtype topElem;
    if (getTopElem(S, topElem)) {
        cout << "栈顶元素: " << topElem << endl;
    }
    
    cout << "出栈序列: ";
    Elemtype e;
    while (!isEmpty(S)) {
        Pop(S, e);
        cout << e << " ";
    }
    cout << endl;
    
    cout << "全部出栈后，栈是否为空: " << (isEmpty(S) ? "是" : "否") << endl;

    return 0;
}