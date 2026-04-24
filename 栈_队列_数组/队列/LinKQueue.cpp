#include<iostream>
using namespace std;

/*

带头节点的版本。
---

#### 1. 空队列状态 (初始化后)

*   `Q.front` 和 `Q.rear` 都指向同一个**头结点**。
*   头结点的 `next` 成员指向 `nullptr`。

// C++ 代码:
// LinkQueue Q;
// InitQueue(Q); // Q.front = Q.rear = new LinkNode; Q.front->next = nullptr;

// 图示:
+-------+     +-----------------+
| Q.front |-->| Head Node       |
+-------+     | data: (unused)  |
              | next: nullptr   |<--+
+-------+     +-----------------+   |
| Q.rear  |-------------------------+
+-------+

---

#### 2. 入队一个元素 (例如 `10`) 后

*   `Q.front` 仍然指向头结点。
*   头结点的 `next` 成员指向第一个数据节点。
*   `Q.rear` 指向最后一个数据节点（也是唯一一个数据节点）。

// C++ 代码:
// Enqueue(Q, 10);

// 图示:
+-------+     +-----------------+     +-----------------+
| Q.front |-->| Head Node       |     | Data Node (10)  |
+-------+     | data: (unused)  |     | data: 10        |
              | next: ----------|---->| next: nullptr   |<--+
              +-----------------+     +-----------------+   |
+-------+                                                   |
| Q.rear  |-------------------------------------------------+
+-------+

---

#### 3. 入队多个元素 (例如 `10, 20, 30`) 后

*   `Q.front` 仍然指向头结点。
*   头结点的 `next` 成员指向第一个数据节点 (`10`)。
*   `Q.rear` 指向最后一个数据节点 (`30`)。

// C++ 代码:
// Enqueue(Q, 10); Enqueue(Q, 20); Enqueue(Q, 30);

// 图示:
+-------+     +-----------------+     +-----------------+     +-----------------+     +-----------------+
| Q.front |-->| Head Node       |     | Data Node (10)  |     | Data Node (20)  |     | Data Node (30)  |
+-------+     | data: (unused)  |     | data: 10        |     | data: 20        |     | data: 30        |
              | next: ----------|---->| next: ----------|---->| next: ----------|---->| next: nullptr   |<--+
              +-----------------+     +-----------------+     +-----------------+     +-----------------+   |
+-------+                                                                                                     |
| Q.rear  |---------------------------------------------------------------------------------------------------+
+-------+
*/

typedef struct LinkNode{
    int data;
    LinkNode* next;
}LinkNode;

typedef struct {
    LinkNode *front;
    LinkNode *rear;
}LinkQueue;

void InitQueue(LinkQueue &Q){
    Q.front= Q.rear=new LinkNode;
    Q.front->next=nullptr;
}

bool EmptyQueue(LinkQueue &Q){
    return Q.front==Q.rear;
}

bool Enqueue(LinkQueue &Q,int e){
    LinkNode* p=new LinkNode;
    if(p==nullptr) return false;
    p->data=e;
    p->next=nullptr;
    Q.rear->next=p;
    Q.rear=p;
    return true; 
}

bool Dequeue(LinkQueue &Q,int &e){
    if(Q.front==Q.rear) return false;
    LinkNode* p=Q.front->next;
    Q.front->next=p->next;
    e=p->data;
    if(p==Q.rear){
        Q.rear=Q.front;
    }
    delete p;p=nullptr;
    return true;
}

int main(){
    LinkQueue Q;
    InitQueue(Q);

    cout << "--- 链式队列测试开始 ---" << endl;
    cout << "1. 初始化后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;

    cout << "2. 依次入队元素: 10, 20, 30" << endl;
    Enqueue(Q, 10);
    Enqueue(Q, 20);
    Enqueue(Q, 30);
    
    cout << "3. 入队后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;

    int e;
    cout << "4. 第一次出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }

    cout << "5. 第二次出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }

    cout << "6. 第三次出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }

    cout << "7. 全部出队后，队列是否为空: " << (EmptyQueue(Q) ? "是" : "否") << endl;

    cout << "8. 尝试对空队列出队: ";
    if (Dequeue(Q, e)) {
        cout << "出队元素: " << e << endl;
    } else {
        cout << "队列为空，出队失败" << endl;
    }
    cout << "--- 链式队列测试结束 ---" << endl;

    return 0;
}
