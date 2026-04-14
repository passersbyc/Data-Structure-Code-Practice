#include <iostream>
using namespace std;
#define InitSize 100

class StaicSeqList{
    public:
        int *data;
        int MaxSize;
        int length;
    StaicSeqList(){
        data=new int[InitSize]();
        MaxSize=InitSize;
        length=0;
    }
    ~StaicSeqList(){
        delete[] data; 
    }
    bool ListInsert(int i,int e){
       int pos=i-1;
       if(pos<0||pos>length) return false;
       if(length>=MaxSize) return false;
       for(int j=length;j>pos;j--){
        data[j]=data[j-1];
       }
       data[pos]=e;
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
            if(data[i]==e) return i+1;
        }
        return 0;
    }
    bool Empty(){
        if(length==0) return true;
        else return false;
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
    }
};

int main(){
    StaicSeqList test;
    int length=10;
    int x;
    for(int i=0;i<length;i++){
        test.ListInsert(1, 10-i);
    }
    test.PrintList();
    test.ListDelete(3, x);
    cout<<x<<"\n";
    test.PrintList();
    cout<<test.length;
    return 0;
}