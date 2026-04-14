#include<iostream>
using namespace std;
#define InitSize 10
class DynameicSeqList{
    public:
        int* data;
        int MaxSize;
        int length;
    
    void InitList(){
        data=new int[InitSize]();
        length=0;
        MaxSize=InitSize;
    }
    void DestroyList(){
        delete[] data;
        data=nullptr;
        length=0;
        MaxSize=0;
    }
    bool IncreaseSize(int len){
        if(len<=0) return false;
        int* temp=data;
        int newSize=MaxSize+len;
        int* newData=new int[newSize]();
        for(int i=0;i<length;i++){
            newData[i]=temp[i];
        }
        data=newData;
        delete[] temp;
        return true;
    }
    bool ListInsert(int i,int e){
        if(i<1||i>length+1) return false;
        if(length>=MaxSize) return false; //这里不规范.
        for(int j=length;j>i-1;j--){
            data[j]=data[j-1];
        }
        data[i-1]=e;
        length++;
        return true;
    }
    bool ListDelete(int i,int& e){
        if(i<1||i>length) return false;
        e=data[i-1];
        for(int j=i;j<length;j++){
            data[j-1]=data[j];
        }
        length--;
        return true;
    }
    int LocateElem(int e){
        for(int i=0;i<length;i++){
            if (data[i]==e) return i+1;
        }
        return 0;
    }
    bool GetElem(int i,int &e){
        if(i<1||i>length) return false;
        e=data[i-1];
        return true;
    }
    void PrintList(){
        for(int i=0;i<length;i++){
            cout<<data[i]<<" ";
        }
        cout<<"\n";
    }
};

int main(){
    DynameicSeqList list;
    list.InitList();
    list.IncreaseSize(100);
    for(int i=0;i<10;i++){
    list.ListInsert(i + 1, i); // 依次在第 1, 2, 3... 个位置插入
}
    list.PrintList();
    return 0;
}