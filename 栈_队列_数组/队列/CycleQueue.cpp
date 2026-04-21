#include<iostream>
using namespace std;

#define MaxSize 100

typedef struct {
    int data[MaxSize];
    int front,rear;
}CQueue;

void InitQueue(CQueue &Q){
    Q.front = 0; // 明确初始化为0
    Q.rear = 0;  // 明确初始化为0
}

bool EmptyQueue(CQueue &Q){
    return Q.front==Q.rear;
}

bool Enqueue(CQueue &Q,int e){
    if((Q.rear+1)%MaxSize==Q.front) return false;
    Q.data[Q.rear]=e;
    Q.rear=(Q.rear+1)%MaxSize;
    return true;
}

bool Dequeue(CQueue &Q, int &e){
    if(Q.front==Q.rear) return false;
    e=Q.data[Q.front];
    Q.front=(Q.front+1)%MaxSize;
    return true;
}

void PrintQueue(CQueue &Q){
    if(Q.front==Q.rear) {
        cout << "队列为空" << endl;
        return ;
    }
    for(int i=Q.front;i!=Q.rear;i=(i+1)%MaxSize){
        cout<<Q.data[i]<<" ";
    }
    cout<<endl;
}

int main(){
    CQueue Q;
    InitQueue(Q);

    cout << "--- 循环队列测试开始 ---" << endl;
    cout << "1. 初始化后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;
    PrintQueue(Q);

    cout << "2. 依次入队元素: 10, 20, 30, 40" << endl;
    Enqueue(Q, 10);
    Enqueue(Q, 20);
    Enqueue(Q, 30);
    Enqueue(Q, 40);
    PrintQueue(Q);

    cout << "3. 入队后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;

    int e;
    cout << "4. 第一次出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }
    PrintQueue(Q);

    cout << "5. 第二次出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }
    PrintQueue(Q);

    cout << "6. 继续入队元素: 50, 60 (测试循环特性)" << endl;
    Enqueue(Q, 50);
    Enqueue(Q, 60);
    PrintQueue(Q);

    cout << "7. 尝试出队所有元素: ";
    while (!EmptyQueue(Q)) {
        Dequeue(Q, e);
        cout << e << " ";
    }
    cout << endl;
    PrintQueue(Q);

    cout << "8. 全部出队后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;

    cout << "9. 尝试对空队列出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }
    cout << "--- 循环队列测试结束 ---" << endl;

    return 0;
}
