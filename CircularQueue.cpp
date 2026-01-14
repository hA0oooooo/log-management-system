#include "CircularQueue.h"

/**
 * 辅助函数：返回两个整数中的较小值
 */
inline int minInt(int a, int b) {
    return (a < b) ? a : b;
}

/**
 * 循环队列构造函数
 * 初始化front和rear为0，count为0
 * 将队列数组所有位置初始化为nullptr
 */
CircularQueue::CircularQueue() : front(0), rear(0), count(0) {
    for (int i = 0; i < CAPACITY; i++) {
        queue[i] = nullptr;
    }
}

CircularQueue::~CircularQueue() {
    clear();
}

/**
 * 循环队列入队操作
 * 
 * 循环队列的实现原理：
 * - 使用front指向队头元素，rear指向下一个插入位置（队尾后一个位置）
 * - 队列未满时：在rear位置插入，rear=(rear+1)%CAPACITY，count++
 * - 队列已满时：覆盖最旧元素（front位置），同时移动front和rear，count不变
 *   这样实现了固定大小队列的循环覆盖机制
 */
void CircularQueue::enqueue(ListNode* node) {
    if (node == nullptr) {
        return;
    }
    
    if (count < CAPACITY) {
        // 队列未满：正常入队
        queue[rear] = node;
        rear = (rear + 1) % CAPACITY;  // rear指针循环前进
        count++;
    } else {
        // 队列已满：覆盖最旧的元素（front位置的元素）
        queue[rear] = node;
        rear = (rear + 1) % CAPACITY;
        front = (front + 1) % CAPACITY;  // front也前进，覆盖最旧元素
        // count保持不变，始终为CAPACITY
    }
}

/**
 * 循环队列出队操作
 * 从队头（front位置）取出元素，front指针循环前进，count减1
 */
ListNode* CircularQueue::dequeue() {
    if (isEmpty()) {
        return nullptr;
    }
    
    ListNode* node = queue[front];
    queue[front] = nullptr;
    front = (front + 1) % CAPACITY;  // front指针循环前进
    count--;
    return node;
}

/**
 * 移除队列中的指定节点
 * 
 * 循环队列删除中间元素的实现方法：
 * 1. 查找目标节点在队列中的位置（相对于front的偏移量removeOffset）
 * 2. 将从removeOffset+1到count-1的所有元素前移一位（原地移动）
 *    使用模运算处理循环边界，计算物理索引
 * 3. 清空最后一个位置（原来的rear-1位置）
 * 4. 更新rear指针和count计数器
 * 
 * 时间复杂度：O(n)，其中n是队列中元素数量
 */
void CircularQueue::removeNode(ListNode* node) {
    if (node == nullptr || isEmpty()) {
        return;
    }
    
    // 查找要移除的节点在队列中的位置（相对于front的偏移）
    int removeOffset = -1;
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % CAPACITY;
        if (queue[idx] == node) {
            removeOffset = i;
            break;
        }
    }
    
    if (removeOffset == -1) {
        return;  // 节点不在队列中
    }
    
    // 原地移动：将removeOffset之后的元素前移一位
    // 移动的元素数量：从removeOffset+1到count-1
    int moveCount = count - removeOffset - 1;

    // 注意：使用模运算处理循环边界，即使队列跨越数组边界也能正确计算索引
    // 例如：front=999, rear=5, count=10（跨越边界）时，模运算确保索引正确回绕
    for (int i = 0; i < moveCount; i++) {
        int srcIdx = (front + removeOffset + 1 + i) % CAPACITY;  // 源位置
        int dstIdx = (front + removeOffset + i) % CAPACITY;      // 目标位置
        queue[dstIdx] = queue[srcIdx];  // 元素前移
    }
    
    // 清空最后一个位置（原来的rear-1位置）
    int lastIdx = (front + count - 1) % CAPACITY;
    queue[lastIdx] = nullptr;
    
    // 更新rear指针（循环后退）和count计数器
    rear = (rear - 1 + CAPACITY) % CAPACITY;
    count--;
}

/**
 * 获取队列中指定索引的元素（用于遍历）
 * 
 * 循环队列的索引计算：
 * - 队列的逻辑索引从0开始（0是最旧元素，count-1是最新元素）
 * - 物理索引通过(front + index) % CAPACITY计算
 * - 这样可以将循环队列线性化访问
 */
ListNode* CircularQueue::getAt(int index) const {
    if (index < 0 || index >= count) {
        return nullptr;
    }
    int idx = (front + index) % CAPACITY;  // 计算物理索引
    return queue[idx];
}

/**
 * 清空队列
 * 将所有位置置为nullptr，重置front、rear和count
 */
void CircularQueue::clear() {
    for (int i = 0; i < CAPACITY; i++) {
        queue[i] = nullptr;
    }
    front = 0;
    rear = 0;
    count = 0;
}


/**
 * 从链表重建队列
 * 
 * 重建策略：从链表尾部开始，取最后min(CAPACITY, list.size())个节点
 * 将链表中的节点指针按从旧到新的顺序放入队列
 */
void CircularQueue::rebuildFromList(const LinkedList& list) {
    clear();
    
    // 从链表尾部开始，取最后min(CAPACITY, list.size())个节点
    int maxCount = minInt(CAPACITY, list.getSize());
    if (maxCount > 0) {
        // 获取head哨兵节点，排除哨兵节点
        ListNode* headSentinel = list.getHead() ? list.getHead()->prev : nullptr;
        ListNode* current = list.getTail();
        // 从链表尾部向前遍历，将节点指针放入队列
        // 队列顺序要求：front到rear是从旧到新，所以queue[0]应该是最旧节点，queue[maxCount-1]是最新节点
        // 使用 queue[maxCount - 1 - i] 来反转存储顺序
        for (int i = 0; i < maxCount && current != nullptr && current != headSentinel; i++) {
            queue[maxCount - 1 - i] = current;
            current = current->prev;
        }
        front = 0;
        rear = maxCount;
        count = maxCount;
    }
}

