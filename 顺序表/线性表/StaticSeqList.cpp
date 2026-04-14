#include <iostream>
using namespace std;
#define InitSize 100  // 定义顺序表的初始最大容量

/**
 * 静态分配顺序表类
 * 特点：使用动态分配数组，但分配后大小固定（虽然这里用new分配，但类名暗示静态特性）
 * 存储结构：逻辑上相邻的元素在物理存储位置上也相邻
 */
class StaicSeqList{
    public:
        int *data;      // 指向动态分配的数组，用于存储顺序表元素
        int MaxSize;    // 顺序表的最大容量
        int length;     // 顺序表当前的实际长度（元素个数）
    
    /**
     * 构造函数：初始化顺序表
     * 分配初始大小为InitSize的数组空间，所有元素初始化为0
     */
    StaicSeqList(){
        data=new int[InitSize]();  // 动态分配数组，并用()初始化为0
        MaxSize=InitSize;          // 设置最大容量
        length=0;                  // 初始长度为0（空表）
    }
    
    /**
     * 析构函数：释放顺序表占用的内存
     * 防止内存泄漏
     */
    ~StaicSeqList(){
        delete[] data;  // 释放动态分配的数组
    }
    
    /**
     * 插入操作：在第i个位置插入元素e
     * @param i 插入位置（从1开始计数，1 <= i <= length+1）
     * @param e 要插入的元素值
     * @return 插入成功返回true，失败返回false
     * 时间复杂度：O(n) - 最坏情况需要移动所有元素
     */
    bool ListInsert(int i,int e){
       int pos=i-1;              // 将1-based位置转换为0-based索引
       if(pos<0||pos>length) return false;  // 检查插入位置是否合法
       if(length>=MaxSize) return false;    // 检查顺序表是否已满
       // 从最后一个元素开始，将从pos位置开始的所有元素后移一位
       for(int j=length;j>pos;j--){
        data[j]=data[j-1];
       }
       data[pos]=e;    // 在pos位置插入新元素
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
            if(data[i]==e) return i+1;  // 找到元素，返回1-based位置
        }
        return 0;  // 未找到
    }
    
    /**
     * 判断顺序表是否为空
     * @return 空表返回true，否则返回false
     * 时间复杂度：O(1)
     */
    bool Empty(){
        if(length==0) return true;
        else return false;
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
    }
};

/**
 * 主函数：测试顺序表的各项功能
 */
int main(){
    StaicSeqList test;     // 创建顺序表对象
    int length=10;         // 准备插入10个元素
    int x;                 // 用于接收删除操作的返回值
    
    // 在表头依次插入10,9,8,...,1（每次都在第1个位置插入）
    // 最终顺序表为：1,2,3,4,5,6,7,8,9,10
    for(int i=0;i<length;i++){
        test.ListInsert(1, 10-i);
    }
    
    test.PrintList();      // 打印当前顺序表
    
    test.ListDelete(3, x); // 删除第3个位置的元素（值为3）
    cout<<x<<"\n";         // 输出被删除的元素
    
    test.PrintList();      // 打印删除后的顺序表
    cout<<test.length;     // 输出当前表长
    
    return 0;
}