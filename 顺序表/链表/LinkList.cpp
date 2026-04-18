#include<iostream>
using namespace std;

/*
单向链表。
*/

typedef struct LNode{
    int data;
    struct LNode *next;
}LNode,*LinkList;

bool InitList(LinkList& L){
    L=new LNode;
    if(L==nullptr) return false; //没内存了，初始化失败。
    L->next=nullptr;
    return true;
}

void DestroyList(LinkList &L){
    LNode *l=L;
    while (l!=nullptr) {
        LNode *temp =l->next;
        delete l;
        l=temp;
    }
    l=nullptr;
}

bool ListInsert(LinkList& L,int i,int e){
    if(i<1) return false;
    LNode *p=L;
    int j=0;
    while(p !=nullptr && j<i-1){
        p=p->next;
        j++;
    }
    if(p==nullptr) return false;
    LinkList temp=new LNode;
    temp->next=p->next;
    temp->data=e;
    p->next=temp;
    return true;
}

bool ListDelete(LinkList &L,int i,int &e){
    if(i<1) return false;
    LNode *p =L;
    int j=0;
    while (p!=nullptr&&j<i-1) {
        p=p->next;
        j++;
    }
    if(p==nullptr||p->next==nullptr) return false;
    LNode *temp = p->next;
    e=temp->data;
    p->next=temp->next;
    delete temp;
    return true;
}


LinkList LocateElem(LinkList L,int e){ 
    //按值查找
    L=L->next;
    while(L!=nullptr){
        if(L->data==e) return L;
        L=L->next;
    }
    return nullptr;
}

LinkList GetElem(LinkList L,int i){
    //按位查找
    if(i<0) return nullptr;
    int j=0;
    while(L!=nullptr&&j<i){
        L=L->next;
        j++;
    }
    //if(L==nullptr) return nullptr; 一样的，如果序列大于链表长度—->nullptr,正好走到尾 ->nullptr
    return L;
}
//注意计算链表的长度，一般不把头节点算进去
int Length(LinkList L){
    int len=0;
    L=L->next;
    while(L!=nullptr){
        len++;
        L=L->next;
    }
    return len;
}

bool IsEmpty(LinkList L){
    return L->next == nullptr;
}

void PrintList(LinkList L){
    /*
    先看路，再走路。
    */
    L=L->next;
    while(L!=nullptr){  
        cout<<L->data<<" ";
        L=L->next;
    }
    cout<<endl;
}


int main(){
    LinkList L;
    if(InitList(L)) {cout<<"链表初始化成功！";};
    for(int i=0;i<10;i++){
        ListInsert(L, i+1, i*10);
    }
    int x=0;
    ListDelete(L, 7, x);
    PrintList(L);
    cout<<"\n"<<x;
    return 0;
}