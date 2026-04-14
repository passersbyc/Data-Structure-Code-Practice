#include<iostream>
using namespace std;
#define InitSize 10  // 定义顺序表的初始最大容量

/**
 * 动态分配顺序表类
 * 特点：支持动态扩容，当空间不足时可以通过IncreaseSize函数扩展容量
 * 存储结构：逻辑上相邻的元素在物理存储位置上也相邻
 */
class DynameicSeqList{
    public:
        int* data;      // 指向动态分配的数组，用于存储顺序表元素
        int MaxSize;    // 顺序表的最大容量
        int length;     // 顺序表当前的实际长度（元素个数）

    /**
     * 初始化顺序表
     * 分配初始大小为InitSize的数组空间，所有元素初始化为0
     * 注意：此设计将初始化从构造函数中分离，需要手动调用InitList
     */
    void InitList(){
        data=new int[InitSize]();  // 动态分配数组，并用()初始化为0
        length=0;                  // 初始长度为0（空表）
        MaxSize=InitSize;          // 设置最大容量
    }
    
    /**
     * 销毁顺序表
     * 释放动态分配的内存，并将相关成员变量重置，防止悬空指针
     */
    void DestroyList(){
        delete[] data;      // 释放动态分配的数组
        data=nullptr;       // 将指针置空，防止悬空指针（野指针）
        length=0;           // 重置长度为0
        MaxSize=0;          // 重置最大容量为0
    }
    
    /**
     * 扩展顺序表的容量
     * @param len 要增加的容量大小
     * @return 扩展成功返回true，失败返回false（当len<=0时）
     * 实现原理：创建一个更大的新数组，将原数据复制过去，然后释放旧数组
     * 时间复杂度：O(n) - 需要复制所有元素
     * 注意：此操作较耗频，实际应用中可以考虑成倍增长策略（如STL vector的2倍增长）
     */
    bool IncreaseSize(int len){
        if(len<=0) return false;    // 参数合法性检查
        int* temp=data;             // 保存原数组指针
        int newSize=MaxSize+len;    // 计算新容量
        int* newData=new int[newSize]();  // 分配新数组，并初始化为0
        // 将原数组中的数据复制到新数组
        for(int i=0;i<length;i++){
            newData[i]=temp[i];
        }
        data=newData;    // 更新data指针指向新数组
        delete[] temp;   // 释放旧数组的内存
        return true;
    }
    
    /**
     * 插入操作：在第i个位置插入元素e
     * @param i 插入位置（从1开始计数，1 <= i <= length+1）
     * @param e 要插入的元素值
     * @return 插入成功返回true，失败返回false
     * 时间复杂度：O(n) - 最坏情况需要移动所有元素
     * 注意：代码中注释"这里不规范"指的是应该自动扩容而不是直接返回false
     */
    bool ListInsert(int i,int e){
        if(i<1||i>length+1) return false;  // 检查插入位置是否合法
        if(length>=MaxSize) return false;  // 检查顺序表是否已满（不规范：应调用IncreaseSize自动扩容）
        // 从最后一个元素开始，将从i-1位置开始的所有元素后移一位
        for(int j=length;j>i-1;j--){
            data[j]=data[j-1];
        }
        data[i-1]=e;    // 在i-1位置插入新元素（0-based索引）
        length++;       // 表长加1
        return true;
    }
    
    /**
     * 删除操作：删除第i个位置的元素
     * @param i 删除位置（从1开始计数，1 <= i <= length）
     * @param e 引用参数，用于返回被删除的元素值
     * @return 删除成功返回true，失败返回false
     * 时间复杂度：O(n) - 最坏情况需要移动所有元素
     */
    bool ListDelete(int i,int& e){
        if(i<1||i>length) return false;  // 检查删除位置是否合法
        e=data[i-1];                     // 保存被删除元素的值
        // 从i位置开始，将后续元素前移一位，覆盖被删除元素
        for(int j=i;j<length;j++){
            data[j-1]=data[j];
        }
        length--;       // 表长减1
        return true;
    }
    
    /**
     * 按值查找：查找元素e在顺序表中的位置
     * @param e 要查找的元素值
     * @return 找到返回位置（从1开始计数），未找到返回0
     * 时间复杂度：O(n) - 需要遍历顺序表
     */
    int LocateElem(int e){
        for(int i=0;i<length;i++){
            if (data[i]==e) return i+1;  // 找到元素，返回1-based位置
        }
        return 0;  // 未找到
    }
    
    /**
     * 按位查找：获取第i个位置的元素值
     * @param i 查找位置（从1开始计数，1 <= i <= length）
     * @param e 引用参数，用于返回元素值
     * @return 查找成功返回true，失败返回false
     * 时间复杂度：O(1) - 随机访问特性
     */
    bool GetElem(int i,int &e){
        if(i<1||i>length) return false;  // 检查位置是否合法
        e=data[i-1];                     // 获取元素值（0-based索引）
        return true;
    }
    
    /**
     * 打印顺序表：输出所有元素
     * 用于调试和查看顺序表内容
     * 时间复杂度：O(n)
     */
    void PrintList(){
        for(int i=0;i<length;i++){
            cout<<data[i]<<" ";
        }
        cout<<"\n";  // 输出换行符，美化输出格式
    }
};

/**
 * 主函数：测试动态顺序表的各项功能
 */
int main(){
    DynameicSeqList list;      // 创建顺序表对象（未初始化）
    list.InitList();           // 初始化顺序表
    list.IncreaseSize(100);    // 扩展容量：从10增加到110
    
    // 在顺序表末尾依次插入0,1,2,...,9
    // 最终顺序表为：0,1,2,3,4,5,6,7,8,9
    for(int i=0;i<10;i++){
        list.ListInsert(i + 1, i);  // 依次在第 1, 2, 3... 个位置插入
    }
    
    list.PrintList();          // 打印顺序表内容
    
    return 0;
}