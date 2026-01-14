#include "LinkedList.h"
#include <iostream>

/**
 * 双向链表构造函数
 * 
 * 哨兵节点的设计：
 * - head和tail是哨兵节点（不存储实际数据），永远存在
 * - head->next指向第一个实际节点，tail->prev指向最后一个实际节点
 * - 使用哨兵节点统一处理边界情况
 * - 初始时head->next=tail, tail->prev=head，size=0
 */
LinkedList::LinkedList() {
    head = new ListNode(LogEntry());
    tail = new ListNode(LogEntry());
    head->next = tail;
    tail->prev = head;
    size = 0;
}

LinkedList::~LinkedList() {
    clear();
    delete head;
    delete tail;
}

/**
 * 双向链表拷贝构造函数（深拷贝）
 *
 * 深拷贝实现方法：
 * 1. 创建新的哨兵节点head和tail
 * 2. 遍历原链表的所有实际节点（从head->next到tail->prev）
 * 3. 对每个节点调用insertTail，创建新节点并复制数据
 * 4. 新链表和原链表完全独立，互不影响
 *
 * 异常安全：如果insertTail抛出异常，清理已分配的哨兵节点并重新抛出
 */
LinkedList::LinkedList(const LinkedList& other) {
    head = new ListNode(LogEntry());
    tail = new ListNode(LogEntry());
    head->next = tail;
    tail->prev = head;
    size = 0;

    try {
        // 深拷贝所有节点：遍历原链表，为每个节点创建新节点
        ListNode* current = other.head->next;
        while (current != other.tail) {
            insertTail(current->data);  // 创建新节点并插入尾部
            current = current->next;
        }
    } catch (...) {
        // 如果发生异常，清理已分配的资源
        clear();  // 清理已插入的实际节点（如果有）
        delete head;
        delete tail;
        throw;  // 重新抛出异常
    }
}

/**
 * 双向链表赋值运算符（深拷贝）
 *
 * 实现方法：拷贝并交换惯用法（copy-and-swap idiom）
 * 1. 判断自赋值（this != &other）
 * 2. 创建临时副本（调用拷贝构造函数，具有异常安全性）
 * 3. 交换当前对象和临时副本的成员变量
 * 4. 临时副本离开作用域时自动清理旧数据
 *
 * 异常安全：强异常安全保证 - 如果拷贝失败，原链表状态保持不变
 */
LinkedList& LinkedList::operator=(const LinkedList& other) {
    if (this != &other) {
        // 创建临时副本（调用拷贝构造函数，具有异常安全性）
        LinkedList temp(other);

        // 交换成员变量
        std::swap(head, temp.head);
        std::swap(tail, temp.tail);
        std::swap(size, temp.size);
        // temp离开作用域时，其析构函数会清理旧数据
    }
    return *this;
}

/**
 * 双向链表头插操作
 * 
 * 实现步骤：
 * 1. 创建新节点newNode
 * 2. 设置newNode->next = head->next（指向原来的第一个节点）
 * 3. 设置newNode->prev = head（指向哨兵节点head）
 * 4. 更新原第一个节点的prev指针指向newNode
 * 5. 更新head->next指向newNode
 * 6. size++
 */
ListNode* LinkedList::insertHead(const LogEntry& entry) {
    ListNode* newNode = new ListNode(entry);
    newNode->next = head->next;
    newNode->prev = head;
    head->next->prev = newNode;  // 原第一个节点的prev指向新节点
    head->next = newNode;         // head的next指向新节点
    size++;
    return newNode;
}

/**
 * 双向链表尾插操作
 * 
 * 实现步骤：
 * 1. 创建新节点newNode
 * 2. 设置newNode->prev = tail->prev（指向原来的最后一个节点）
 * 3. 设置newNode->next = tail（指向哨兵节点tail）
 * 4. 更新原最后一个节点的next指针指向newNode
 * 5. 更新tail->prev指向newNode
 * 6. size++
 */
ListNode* LinkedList::insertTail(const LogEntry& entry) {
    ListNode* newNode = new ListNode(entry);
    newNode->prev = tail->prev;
    newNode->next = tail;
    tail->prev->next = newNode;  // 原最后一个节点的next指向新节点
    tail->prev = newNode;         // tail的prev指向新节点
    size++;
    return newNode;
}

/**
 * 按行号删除节点（行号从1开始）
 *
 * 实现方法：
 * 1. 验证行号有效性（1到size之间）
 * 2. 调用getNodeByLine找到对应节点
 * 3. 调用deleteNode删除节点
 * 4. 释放节点内存，返回nullptr（避免内存泄漏）
 *
 * 注意：不再返回节点指针，调用者不应再使用返回的指针
 */
ListNode* LinkedList::deleteByLine(int lineNum) {
    if (lineNum < 1 || lineNum > size) {
        return nullptr;
    }

    ListNode* node = getNodeByLine(lineNum);
    if (node) {
        deleteNode(node);
        delete node;  // 释放节点内存
    }
    return nullptr;  // 总是返回nullptr，防止调用者误用
}

/**
 * 删除指定节点（双向链表删除操作）
 *
 * 双向链表删除的实现步骤：
 * 1. 验证节点有效性（不能是nullptr、head或tail）
 * 2. 验证节点属于当前链表（通过检查指针连接关系）
 * 3. 更新前驱节点的next指针：node->prev->next = node->next
 * 4. 更新后继节点的prev指针：node->next->prev = node->prev
 * 5. size--
 *
 * 只断开节点连接，不释放内存，由调用者负责delete
 */
void LinkedList::deleteNode(ListNode* node) {
    if (node == nullptr || node == head || node == tail) {
        return;
    }

    // 验证节点属于当前链表：检查指针连接关系
    // 如果节点不属于当前链表，这些检查可能失败（但并非绝对可靠）
    if (node->prev == nullptr || node->next == nullptr ||
        node->prev->next != node || node->next->prev != node) {
        // 节点指针不一致，可能不属于当前链表
        return;
    }

    // 双向链表删除：更新前驱和后继节点的指针
    node->prev->next = node->next;  // 前驱节点的next指向后继节点
    node->next->prev = node->prev;  // 后继节点的prev指向前驱节点
    size--;
}

/**
 * 按行号查找节点（行号从1开始）
 * 
 * 实现方法：
 * 1. 验证行号有效性
 * 2. 从head->next开始遍历，计数从1开始
 * 3. 当count==lineNum时，返回当前节点
 * 4. 时间复杂度O(n)
 */
ListNode* LinkedList::getNodeByLine(int lineNum) const {
    if (lineNum < 1 || lineNum > size) {
        return nullptr;
    }
    
    ListNode* current = head->next;  // 从第一个实际节点开始
    int count = 1;
    while (current != tail && count < lineNum) {
        current = current->next;
        count++;
    }
    
    return (current != tail) ? current : nullptr;
}

/**
 * 清空链表
 * 
 * 实现步骤：
 * 1. 遍历所有实际节点（从head->next到tail->prev）
 * 2. 保存下一个节点的指针，然后delete当前节点
 * 3. 重置head和tail的连接关系
 * 4. size置为0
 * 
 * 不删除哨兵节点head和tail
 */
void LinkedList::clear() {
    ListNode* current = head->next;
    while (current != tail) {
        ListNode* next = current->next;  // 保存下一个节点指针
        delete current;                   // 释放当前节点
        current = next;                   // 移动到下一个节点
    }
    head->next = tail;  // 重置哨兵节点连接
    tail->prev = head;
    size = 0;
}

/**
 * 深拷贝链表
 *
 * 实现方法：
 * 1. 创建新的空链表（包含新的哨兵节点）
 * 2. 遍历当前链表的所有实际节点
 * 3. 对每个节点调用insertTail，创建新节点并复制数据
 * 4. 返回新链表
 *
 * 用途：用于UNDO操作时保存链表状态
 * 注意：依赖编译器的返回值优化（RVO）避免额外拷贝开销
 */
LinkedList LinkedList::deepCopy() const {
    LinkedList newList;
    ListNode* current = head->next;
    while (current != tail) {
        newList.insertTail(current->data);  // 创建新节点并复制数据
        current = current->next;
    }
    return newList;
}

