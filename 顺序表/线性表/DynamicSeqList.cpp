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
        if(i<1||i>length) return false;
        if(length>=MaxSize) return false; //这里不规范
        for(int j=length;j>i-1;j--){
            data[j]=data[j-1];
        }
        data[i-1]=e;
        length++;
        return true;
    }
    bool ListDelete(int i,int& e){
        if(i<1||i>length) return false;

    }  
};

int main(){
    return 0;
}