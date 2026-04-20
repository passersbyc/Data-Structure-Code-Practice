#include<iostream>
using namespace std;
#define MaxSize 100

typedef struct {
    int data[MaxSize];
    int top0;
    int top1;
}ShStack;

void InitShStack(ShStack& S){
    S.top0=-1;
    S.top1=MaxSize;
}

bool StackFull(ShStack S){
    return S.top0+1==S.top1;
}

bool StackEmpty(ShStack S){
    return (S.top0==0&&S.top1==MaxSize);
}

bool Push(ShStack& S,int e,int NumTop){
    if(StackFull(S)) return false;
    if(NumTop==0){
        S.data[++S.top0]=e;
        return true;
    }
    if(NumTop==1){
        S.data[--S.top1]=e;
        return true;
    }
    return false;
}

bool Pop(ShStack& S,int& e,int NumTop){
    if(StackEmpty(S)) return false;
    if(NumTop==0){
        e=S.data[--S.top0];
        return true;
    }
    if(NumTop==1){
        e=S.data[++S.top1];
        return true;
    }
    return false;
}

int main(){
    cout<<" ";
    return 0;
}