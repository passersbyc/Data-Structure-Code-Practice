#include<iostream>
using namespace std;

typedef struct DNode{
    int data;
    struct DNode *prior;
    struct DNode *next;
}DNode,*DLinkList;

bool InitDList(DLinkList &L){
    //头指针不存储数据
    L=new DNode;
    if(L==nullptr) return false;
    L->next=nullptr;
    L->prior=nullptr;
    return true;
}

void DestroyList(DLinkList &L){
    DLinkList l=L;
    while(l!=nullptr){
        DLinkList temp=l->next;
        delete l;
        l=temp;
    }
    L=nullptr;
}
bool InsertDLink(DLinkList &L,int e){
    DLinkList p= new DNode;
    p->next=L->next;
    p->prior=L;
    L->next->prior = p;
    p->data=e;
    L->next=p;
    return true;
}
bool isEmpty(DLinkList L){
    return L->next == nullptr;
}

int main(){
    cout<<" ";
    return 0;
}