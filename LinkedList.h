#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "LogEntry.h"

/**
 * 双向链表节点
 */
struct ListNode {
    LogEntry data;
    ListNode* prev;
    ListNode* next;
    
    ListNode(const LogEntry& entry) : data(entry), prev(nullptr), next(nullptr) {}
};

/**
 * 双向链表类
 * 用于存储所有日志条目
 */
class LinkedList {
private:
    ListNode* head;      // 头节点（哨兵节点）
    ListNode* tail;      // 尾节点（哨兵节点）
    int size;            // 链表大小
    
public:
    LinkedList();
    ~LinkedList();
    
    /**
     * 拷贝构造函数（深拷贝）
     */
    LinkedList(const LinkedList& other);

    /**
     * 赋值运算符（深拷贝）
     */
    LinkedList& operator=(const LinkedList& other);
    
    /**
     * 在链表头部插入节点
     * @param entry 日志条目
     * @return 新插入的节点指针
     */
    ListNode* insertHead(const LogEntry& entry);
    
    /**
     * 在链表尾部插入节点
     * @param entry 日志条目
     * @return 新插入的节点指针
     */
    ListNode* insertTail(const LogEntry& entry);
    
    /**
     * 删除指定行号的节点（行号从1开始）
     * @param lineNum 行号
     * @return 被删除的节点指针，如果不存在返回nullptr
     */
    ListNode* deleteByLine(int lineNum);
    
    /**
     * 根据节点指针删除节点
     * @param node 要删除的节点指针
     */
    void deleteNode(ListNode* node);
    
    /**
     * 获取指定行号的节点指针（行号从1开始）
     * @param lineNum 行号
     * @return 节点指针，如果不存在返回nullptr
     */
    ListNode* getNodeByLine(int lineNum) const;
    
    /**
     * 获取链表大小
     * @return 节点数量
     */
    int getSize() const { return size; }
    
    /**
     * 判断链表是否为空
     * @return true表示为空
     */
    bool isEmpty() const { return size == 0; }
    
    /**
     * 获取头节点（第一个实际节点）
     * @return 头节点指针
     */
    ListNode* getHead() const { return head->next; }
    
    /**
     * 获取尾节点（最后一个实际节点）
     * @return 尾节点指针
     */
    ListNode* getTail() const { return tail->prev; }
    
    /**
     * 清空链表
     */
    void clear();
    
    /**
     * 深拷贝链表
     * @return 新的链表对象
     */
    LinkedList deepCopy() const;
};

#endif // LINKED_LIST_H

