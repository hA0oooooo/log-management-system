#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#include "LinkedList.h"

/**
 * 循环队列类
 * 固定大小1000，存储最近1000条日志的节点指针
 */
class CircularQueue {
private:
    static const int CAPACITY = 1000;
    ListNode* queue[CAPACITY];  // 存储节点指针的数组
    int front;                  // 队头索引
    int rear;                   // 队尾索引（下一个插入位置）
    int count;                  // 当前元素数量
    
public:
    CircularQueue();
    ~CircularQueue();
    
    /**
     * 入队：添加新的日志节点指针
     * 如果队列已满，覆盖最旧的元素
     * @param node 要入队的节点指针
     */
    void enqueue(ListNode* node);
    
    /**
     * 出队：移除队头元素
     * @return 被移除的节点指针
     */
    ListNode* dequeue();
    
    /**
     * 移除指定的节点指针（如果存在）
     * @param node 要移除的节点指针
     */
    void removeNode(ListNode* node);
    
    /**
     * 获取队列中元素数量
     * @return 元素数量
     */
    int getCount() const { return count; }
    
    /**
     * 判断队列是否为空
     * @return true表示为空
     */
    bool isEmpty() const { return count == 0; }
    
    /**
     * 判断队列是否已满
     * @return true表示已满
     */
    bool isFull() const { return count == CAPACITY; }
    
    /**
     * 获取指定索引的节点指针（用于遍历）
     * @param index 索引（0到count-1）
     * @return 节点指针
     */
    ListNode* getAt(int index) const;
    
    /**
     * 清空队列
     */
    void clear();
    
    
    /**
     * 从链表重建队列（用于UNDO恢复）
     * @param list 链表对象
     */
    void rebuildFromList(const LinkedList& list);
};

#endif // CIRCULAR_QUEUE_H

