// /Users/passersbyc/代码/数据结构代码实践/栈_队列_数组/队列/LinkQueue_nohead.cpp
#include <iostream>
#include <cstdlib> // For exit()

using namespace std;

// 节点结构体
typedef struct LinkNode {
    int data;
    LinkNode* next;
} LinkNode;

// 队列结构体
typedef struct {
    LinkNode* front; // 队头指针，指向第一个数据节点
    LinkNode* rear;  // 队尾指针，指向最后一个数据节点
} LinkQueue;

// 初始化队列
void InitQueue(LinkQueue& Q) {
    Q.front = nullptr; // 初始时，队头和队尾都为空
    Q.rear = nullptr;
}

// 判断队列是否为空
bool EmptyQueue(LinkQueue Q) { // 不修改队列，所以参数可以不加引用
    return Q.front == nullptr; // 或者 Q.rear == nullptr
}

// 入队操作
bool Enqueue(LinkQueue& Q, int e) {
    LinkNode* p = new LinkNode; // 创建新节点
    if (p == nullptr) { // 内存分配失败
        cerr << "内存分配失败，无法入队！" << endl;
        return false;
    }
    p->data = e;
    p->next = nullptr; // 新节点作为队尾，其next指向nullptr

    if (EmptyQueue(Q)) { // 如果队列为空，新节点既是队头也是队尾
        Q.front = p;
        Q.rear = p;
    } else { // 队列不为空，将新节点接到队尾
        Q.rear->next = p;
        Q.rear = p; // 更新队尾指针
    }
    return true;
}

// 出队操作
bool Dequeue(LinkQueue& Q, int& e) {
    if (EmptyQueue(Q)) { // 队列为空，无法出队
        return false;
    }

    LinkNode* p = Q.front; // p指向要出队的节点
    e = p->data;           // 取出数据

    Q.front = Q.front->next; // 队头指针后移

    if (Q.front == nullptr) { // 如果出队后队列变空，需要更新rear指针
        Q.rear = nullptr;
    }

    delete p; // 释放节点内存
    p = nullptr; // 避免悬空指针
    return true;
}

// 打印队列元素
void PrintQueue(LinkQueue Q) { // 不修改队列，所以参数可以不加引用
    if (EmptyQueue(Q)) {
        cout << "队列为空" << endl;
        return;
    }
    cout << "队列元素: ";
    LinkNode* current = Q.front;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

// 主函数测试
int main() {
    LinkQueue Q;
    InitQueue(Q);

    cout << "--- 不带头结点链式队列测试开始 ---" << endl;
    cout << "1. 初始化后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;
    PrintQueue(Q);

    cout << "2. 依次入队元素: 10, 20, 30" << endl;
    Enqueue(Q, 10);
    Enqueue(Q, 20);
    Enqueue(Q, 30);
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

    cout << "6. 第三次出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }
    PrintQueue(Q);

    cout << "7. 全部出队后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;

    cout << "8. 尝试对空队列出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }
    cout << "--- 不带头结点链式队列测试结束 ---" << endl;

    return 0;
}
