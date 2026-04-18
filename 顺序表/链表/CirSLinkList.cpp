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
    //i->插入的位序，j=i-1;
    /*
    分类讨论：
    1. i<1 -> 不符合位序的定义; 没有实际意义。
    2. 1<= i <=length -> 直接创建搭桥连接三步走。
    3. i=length+1 -> 实际上也可以，假设原链表长度为3，i=4，相当于在第四位插入。从开始输入数据开始也可以理解，InsertList(L,1,2),刚开始时，length=0；
    4. i>length+1 -> 超出范围。
    */
    LinkList p=L; int j=0;  //就像 p[0]
    //这就是为啥要加入 L==nullptr ,为了防止 p->next=nullptr（也就是空链表，同时也可以防止头指针循环）,直接空指针报错。
    /*
    对于退出条件，分类讨论：
    1. p->next==L AND j <i-1 -> p为尾节点，并且i>length+1。      -> 不符合符合条件，需要排除。
    2. p->next!=L AND j==i-1 -> p不为尾节点，并且 1<=i<=length。 -> 符合条件。
    3. p->next==L AND j==i-1 -> p为尾节点，并且i=length+1        -> 符合条件
    */
    while(p->next !=L&& j<i-1){
        j++;
        p=p->next;
    }
    if(j!=i-1) return false;   //这里有一处错误，原条件: j!=i-1&&p->next==L,实际上p->next==L是可以的，相当于p是尾节点，可以进行尾插。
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