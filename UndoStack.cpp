#include "UndoStack.h"
#include "LinkedList.h"

/**
 * 撤销栈构造函数
 * top初始化为-1，表示空栈（数组索引从0开始）
 */
UndoStack::UndoStack() : top(-1) {}

/**
 * 压栈操作：保存当前系统状态
 * 
 * 栈的实现原理：
 * - 使用固定大小数组stack[MAX_SIZE]，MAX_SIZE=5
 * - top指向栈顶元素（最后一个有效元素）
 * - 栈满时移除栈底元素（stack[0]），所有元素前移，实现循环覆盖
 * 
 * 状态保存方法：
 * 1. 栈满时，先清空栈底元素，然后所有元素前移
 * 2. top++，指向新的栈顶位置
 * 3. 深拷贝链表和BST（创建新节点，完全独立的状态）
 * 4. 保存队列中节点的行号序列（基于原始list查找，因为队列指针指向原始list）
 * 
 * 保存行号而不是指针的原因：
 * - 队列中存储的是指向原始list节点的指针
 * - 深拷贝后的list有新的节点，指针已失效
 * - 通过行号可以在深拷贝后的list中找到对应节点，重建队列
 */
void UndoStack::push(const LinkedList& list, const CircularQueue& queue, const BST& bst) {
    // 如果栈已满，移除最旧的元素（栈底）
    if (isFull()) {
        // 清空栈底元素
        stack[0].list.clear();
        stack[0].bst.clear();
        stack[0].queueCount = 0;
        for (int i = 0; i < 1000; i++) {
            stack[0].queueLineNumbers[i] = 0;
        }
        
        // 将所有元素前移一位（使用赋值操作符，会触发SystemSnapshot的赋值操作）
        // 栈底元素被覆盖，栈顶位置空出
        for (int i = 0; i < MAX_SIZE - 1; i++) {
            stack[i] = stack[i + 1];
        }
        top = MAX_SIZE - 2;  // 更新top指向新的栈顶（原倒数第二个位置）
    }
    
    top++;  // 栈顶指针上移
    
    // 深拷贝链表和BST（创建完全独立的状态副本）
    stack[top].list = list.deepCopy();
    stack[top].bst = bst.deepCopy();
    
    // 保存队列中节点的行号序列
    // 队列中的指针指向原始list的节点，在原始list中查找行号
    stack[top].queueCount = queue.getCount();
    
    // 遍历队列，对每个节点找到它在原始链表中的行号
    for (int i = 0; i < queue.getCount(); i++) {
        ListNode* queueNode = queue.getAt(i);
        if (queueNode == nullptr) {
            stack[top].queueLineNumbers[i] = 0;
            continue;
        }
        
        // 在原始链表中查找该节点的行号（通过指针比较）
        bool found = false;
        int listSize = list.getSize();
        for (int lineNum = 1; lineNum <= listSize; lineNum++) {
            ListNode* node = list.getNodeByLine(lineNum);
            if (node == queueNode) {
                stack[top].queueLineNumbers[i] = lineNum;
                found = true;
                break;
            }
        }
        
        if (!found) {
            // 节点不在链表中，设置0作为标记
            stack[top].queueLineNumbers[i] = 0;
        }
    }
}

/**
 * 出栈操作：恢复上一次的系统状态
 * 
 * 状态恢复方法：
 * 1. 判断栈是否为空
 * 2. 从栈顶元素（stack[top]）中恢复链表和BST
 *    - stack中保存的是深拷贝，再次深拷贝给外部变量
 *    - 外部变量和栈中的状态完全独立
 * 3. 根据保存的行号重建队列
 *    - 在恢复后的list中，根据行号找到对应的节点
 *    - 将这些节点按顺序重新入队
 * 4. top--，栈顶指针下移
 * 
 * 再次深拷贝的原因：
 * - stack中保存的状态保留（可能继续UNDO）
 * - 外部变量和栈中的状态互不影响
 */
bool UndoStack::pop(LinkedList& list, CircularQueue& queue, BST& bst) {
    if (isEmpty()) {
        return false;
    }
    
    // 恢复链表和BST：从栈顶元素中深拷贝状态
    list = stack[top].list.deepCopy();
    bst = stack[top].bst.deepCopy();
    
    // 根据行号重建队列（使用恢复后的list）
    queue.clear();
    for (int i = 0; i < stack[top].queueCount; i++) {
        int lineNum = stack[top].queueLineNumbers[i];
        if (lineNum > 0 && lineNum <= list.getSize()) {
            ListNode* node = list.getNodeByLine(lineNum);
            if (node != nullptr) {
                queue.enqueue(node);  // 按原顺序重新入队
            }
        }
    }
    
    top--;  // 栈顶指针下移
    return true;
}

/**
 * 清空栈
 * top置为-1，表示空栈
 */
void UndoStack::clear() {
    top = -1;
}

