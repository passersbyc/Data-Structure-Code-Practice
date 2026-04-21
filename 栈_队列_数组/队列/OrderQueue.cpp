#include<iostream>
using namespace std;

#define MaxSize 10

typedef struct{
    int data[MaxSize];
    int front,rear;
}OQueue;

void  InitQueue(OQueue &Q){
    Q.front=Q.rear=0;
}

bool EmptyQueue(OQueue &Q){
    return Q.front==Q.rear;
}

bool Enqueue(OQueue &Q,int e){
    if(Q.rear+1==MaxSize) return false;
    Q.data[Q.rear]=e;
    Q.rear++;
    return true;
}

bool Dequeue(OQueue &Q,int &e){
    if(Q.front==Q.rear) return false;
    e=Q.data[Q.front];
    Q.front++;
    return true;
}

void PrintQueue(OQueue &Q){
    for(int i=Q.front;i<Q.rear;i++){
        cout<<Q.data[i]<<" ";
    }
    cout<<endl;
}


int main(){
    OQueue Q;
    InitQueue(Q);

    cout << "--- 顺序队列 (非循环) 假溢出演示 ---" << endl;
    cout << "队列最大容量 (MaxSize): " << MaxSize << endl;
    cout << "1. 初始化后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;
    PrintQueue(Q);

    cout << "\n2. 尝试入队直到队列满 (MaxSize-1个元素):" << endl;
    for (int i = 1; i < MaxSize; ++i) { // 入队 MaxSize-1 个元素
        if (Enqueue(Q, i * 10)) {
            cout << "入队 " << i * 10 << " 成功. ";
        } else {
            cout << "入队 " << i * 10 << " 失败 (队列已满). ";
        }
        cout << "front=" << Q.front << ", rear=" << Q.rear << endl;
    }
    PrintQueue(Q);
    cout << "当前队列状态: front=" << Q.front << ", rear=" << Q.rear << endl;

    cout << "\n3. 再次尝试入队一个元素 (此时队列已满):" << endl;
    if (Enqueue(Q, 100)) {
        cout << "入队 100 成功." << endl;
    } else {
        cout << "入队 100 失败 (队列已满)." << endl;
    }
    PrintQueue(Q);
    cout << "当前队列状态: front=" << Q.front << ", rear=" << Q.rear << endl;

    cout << "\n4. 出队 3 个元素，释放前端空间:" << endl;
    int e;
    for (int i = 0; i < 3; ++i) {
        if (Dequeue(Q, e)) {
            cout << "出队 " << e << " 成功. ";
        } else {
            cout << "出队失败 (队列为空). ";
        }
        cout << "front=" << Q.front << ", rear=" << Q.rear << endl;
    }
    PrintQueue(Q);
    cout << "当前队列状态: front=" << Q.front << ", rear=" << Q.rear << endl;
    cout << "注意: 此时队列前端有空闲空间，但 rear 已经到达 MaxSize。" << endl;

    cout << "\n5. 再次尝试入队一个元素 (演示假溢出):" << endl;
    if (Enqueue(Q, 110)) {
        cout << "入队 110 成功." << endl;
    } else {
        cout << "入队 110 失败 (队列已满，发生假溢出)." << endl;
    }
    PrintQueue(Q);
    cout << "当前队列状态: front=" << Q.front << ", rear=" << Q.rear << endl;

    cout << "\n--- 假溢出演示结束 ---" << endl;

    return 0;
}
