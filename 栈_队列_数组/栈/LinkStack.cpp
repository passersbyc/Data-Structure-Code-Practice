#include<iostream>
using namespace std;

typedef int Elemtype;

typedef struct StackNode{
    int data;
    StackNode* next;
}StackNode,*LinkList;

void InitStack(LinkList &S){
    S=nullptr;
}

bool isEmpty(LinkList S){
    return S==nullptr;
}

bool Push(LinkList &S,Elemtype e){
    StackNode* p=new StackNode;
    if(p==nullptr) return false;
    p->data=e;
    p->next=S;
    S=p;
    return true;
}

bool Pop(LinkList &S ,Elemtype& e){
    if(S==nullptr) return false;
    e=S->data;
    LinkList temp=S;
    S=S->next;
    delete temp;
    return true;
}

bool GetTopElem(LinkList& S,int& x){
    if(S==nullptr) return false;
    x=S->data;
    return true;
}

int Length(LinkList S){
    if(S==nullptr) return 0;
    int len=1;
    while(S->next!=nullptr){
        len++;S=S->next;
    }
    return len;
}

int main() {
    LinkList S;
    InitStack(S);

    cout << "--- 链栈测试开始 ---" << endl;
    cout << "1. 初始化后，栈是否为空: " << (isEmpty(S) ? "是" : "否") << endl;

    cout << "2. 依次压入元素: 10, 20, 30" << endl;
    Push(S, 10);
    Push(S, 20);
    Push(S, 30);

    cout << "3. 当前栈的长度: " << Length(S) << endl;

    int topElem;
    if (GetTopElem(S, topElem)) {
        cout << "4. 当前栈顶元素: " << topElem << endl;
    }

    cout << "5. 开始依次出栈: ";
    int e;
    while (!isEmpty(S)) {
        Pop(S, e);
        cout << e << " ";
    }
    cout << endl;

    cout << "6. 全部出栈后，栈的长度: " << Length(S) << endl;
    cout << "7. 此时栈是否为空: " << (isEmpty(S) ? "是" : "否") << endl;

    return 0;
}