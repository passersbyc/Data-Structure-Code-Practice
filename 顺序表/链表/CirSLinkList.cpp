#include<iostream>
using namespace std;

typedef struct LNode{
    int data;
    LNode* next;
}LNode,*LinkList;

bool InitList(LinkList &L){
    L=new LNode;
    if(L==nullptr) return false;
    L->data=0;
    L->next=L;
    return true;
}

void DestroyList(LinkList &L){
    if(L==nullptr) return;
    LinkList deleteP=L->next;
    LinkList tempP;
    while(deleteP!=L){
        tempP=deleteP;
        deleteP=deleteP->next;
        delete tempP;
    }
    delete L;
    L=nullptr;
}
bool isEmpty(LinkList L){
    return L==L->next;
}

int Length(LinkList L){
    int len=0;
    LinkList p=L->next;
    while (p!=L) {
        len++;
        p=p->next;
    }
    return len;
}

bool InsertList(LinkList &L,int i,int e){
    if(i<1) return false;
    LinkList x=L;
    int j=0;
    while(x->next!=L&&j<i-1){
        j++;
        x=x->next;
    }
    if(j!=i-1) return false;
    LinkList p=new LNode;
    p->data=e;
    p->next=x->next;
    x->next=p;
    return true;
}

bool DeleteList(LinkList &L,int i,int &e){
    if(i<0||L==nullptr) return false;
    LinkList p=L;
    int j=0;
    while(p->next!=L&&j<i-1){
        p=p->next;
        j++;
    }

    if(j!=i-1||p->next!=L) return false;

    LinkList temp=p->next;
    e=temp->data;
    p->next=temp->next;
    delete temp;
    return true;
}
int LocateElem(LinkList L,int e){
    if(L==nullptr) return 0;
    int i=1;
    LinkList p=L->next;
    while(p!=L){
        if(p->data==e) return i;
        i++;
        p=p->next;
    }
    return 0;
}
// 要好好研究一下
bool GaiBiaoList(LinkList L,int i,int e){
    if(i<1) return false;
    LinkList p=L;
    int j=0;
    while(p->next!=L&&j<i-1){
        j++;
        p=p->next;
    }
    if(j!=i-1||p->next==L) return false;
    (p->next)->data=e;
    return true;
}


int main(){

    return 0;
}