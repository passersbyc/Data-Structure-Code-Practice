#include<iostream>
using namespace std;
//单向循环链表
typedef struct LNode{
    int data;
    LNode* next;
}LNode,*LinkList;

// 初始化链表

bool InitList(LinkList &L){
    L=new LNode;
    if(L==nullptr) return false;
    L->data=0;
    L->next=L;
    return true;
}
// 删除链表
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
    //和不循环链表相比，需要加入 L==nullptr 
    if(i<1||L==nullptr) return false;
    LinkList p=L;
    int j=0;
    //这就是为啥要加入 L==nullptr ,为了防止 p->next=nullptr（也就是空链表，同时也可以防止头指针循环）,直接空指针报错。
    while(p->next !=L&& j<i-1){
        j++;
        p=p->next;
    }
    //为啥 
    if(p->next==L||j!=i-1) return false;
    LinkList temp = new LNode;
    temp->data=e;
    temp->next=p->next;
    p->next=temp;
    return true;
}

bool DeleteList(LinkList &L,int i,int &e){
    if(i<0||L==nullptr) return false;
    LinkList p=L;
    int j=0;

    //本质上是在找i前面的一个点。
    //p->next!=L 尾节点前面的点。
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
bool GaiBiaoList(LinkList &L,int i,int e){
    if(i<1||L==nullptr) return false;
    int j=0;
    LinkList p=L;
    while(j<i-1&&p->next!=L){
        j++;
        p=p->next;
    }
    if(j!=i-1||p->next==L) return false;
    p->next->data=e;
    return true;
}


int main(){
    cout<<"test";
    return 0;
}