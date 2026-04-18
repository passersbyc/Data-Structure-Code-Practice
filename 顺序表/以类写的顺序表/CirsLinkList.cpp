#include<iostream>
using namespace std;

typedef struct Node{
    int data;
    Node* next;  
}CNode,*LinkList;

class CirsLinkList{
    private:
        int length;
        CNode* L;  //头指针
    
    public:
        CirsLinkList() {
            CNode* L=new CNode;
            this->L=L;
            this->length=0;
            L->next=L;
            L->data=0;
            L=nullptr;
        }

        ~CirsLinkList() {
            if(this->L==nullptr) return;
            LinkList p=this->L->next;
            while(p!=this->L){
                LinkList temp=p->next;
                delete p;
                p=temp;
            }
            delete this->L;
            this->L=nullptr;
            this->length=0;
        }
        
        bool InsertList(int i,int e){
            LinkList p;
            if(!_find(p, i)) return false; 
            CNode* temp=new CNode;
            temp->next=p->next;
            temp->data=e;
            p->next=temp;
            this->length++;
            return true;
        }
        
        bool DeleteList(int i,int &e){
            LinkList p;
            if(!_find(p, i)||p->next==this->L) return false;
            LinkList temp=p->next;
            p->next=temp->next;
            e=temp->data;
            delete temp;
            this->length--;
            return true;
        }

        int getLength(){
            /*
            if(this->L==nullptr) return 0;
            int l=1;
            LinkList p=this->L->next;
            while (p!=this->L) {
                l++;p=p->next;
            }
            return l;
            */
            return this->length;
        }
        
        bool GaiBiaoList(int i,int e){
            LinkList p;
            if(!_find(p, i)||p->next==this->L) return false;
            p->next->data=e;
            return true;
        }
        
        int getElem(int i){
            LinkList p;
            if(!_find(p, i)||p->next==this->L) return 0;
            return p->next->data;
        }
        int LocateElem(int e){
            if(this->L==nullptr) return 0;
            int i=0;
            LinkList p=this->L->next;
            while (p!=this->L) {
                i++;
                if(p->data==e) return i;
                p=p->next;
            }
            return 0;
        }

        bool _find(LinkList &p,int i) const{
            if(i<1||this->L==nullptr) return false;
            CNode* temp=this->L;int j=0;
            while (temp->next!=this->L&&j<i-1) {
                temp=temp->next;j++;
            }
            if(j!=i-1) return false;
            p=temp;
            return true;
        }
        void PrintList(){
            if(this->L==nullptr) return;
            LinkList p=this->L->next;
            while (p!=this->L) {
                cout<<p->data<<" ";
                p=p->next;
            }
        }

};



int main() {
    CirsLinkList list;
    
    // 测试插入
    for(int i=1; i<=5; i++) {
        list.InsertList(i, i*10); // 插入 10, 20, 30, 40, 50
    }
    cout << "初始链表: ";
    list.PrintList();
    
    // 测试改表
    list.GaiBiaoList(3, 99); // 把第3个元素（30）改成 99
    cout << "改表后: ";
    list.PrintList();
    
    // 测试删除
    int e;
    list.DeleteList(2, e); // 删掉第2个元素（20）
    cout << "删掉的元素: " << e << endl;
    cout << "删表后: ";
    list.PrintList();
    
    // 测试查找
    cout << "查找元素99的位置: " << list.LocateElem(99) << endl;
    cout << "获取第4个位置的元素: " << list.getElem(4) << endl;
    
    return 0;
}