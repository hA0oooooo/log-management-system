#ifndef UNDO_STACK_H
#define UNDO_STACK_H

#include "LinkedList.h"
#include "CircularQueue.h"
#include "BST.h"

/**
 * 系统状态快照
 * 用于UNDO操作
 */
struct SystemSnapshot {
    LinkedList list;                    // 链表状态
    BST bst;                            // BST状态
    int queueLineNumbers[1000];         // 队列中节点的行号序列
    int queueCount;                     // 队列中节点数量
    
    SystemSnapshot() : queueCount(0) {
        for (int i = 0; i < 1000; i++) {
            queueLineNumbers[i] = 0;
        }
    }
};

/**
 * 撤销栈类
 * 最多保存最近5次DELETE操作的状态
 */
class UndoStack {
private:
    static const int MAX_SIZE = 5;
    SystemSnapshot stack[MAX_SIZE];
    int top;  // 栈顶索引
    
public:
    UndoStack();
    
    /**
     * 压栈：保存当前系统状态
     * @param list 当前链表状态
     * @param queue 当前循环队列状态（用于提取行号）
     * @param bst 当前BST状态
     */
    void push(const LinkedList& list, const CircularQueue& queue, const BST& bst);
    
    /**
     * 出栈：恢复上一次的状态
     * @param list 输出的链表状态
     * @param queue 输出的循环队列状态（根据行号重建）
     * @param bst 输出的BST状态
     * @return true表示成功，false表示栈为空
     */
    bool pop(LinkedList& list, CircularQueue& queue, BST& bst);
    
    /**
     * 判断栈是否为空
     * @return true表示为空
     */
    bool isEmpty() const { return top == -1; }
    
    /**
     * 判断栈是否已满
     * @return true表示已满
     */
    bool isFull() const { return top == MAX_SIZE - 1; }
    
    /**
     * 清空栈
     */
    void clear();
};

#endif // UNDO_STACK_H

