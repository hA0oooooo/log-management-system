#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "LinkedList.h"
#include "CircularQueue.h"
#include "BST.h"
#include "KMP.h"
#include "UndoStack.h"

using namespace std;

// 全局数据结构
LinkedList logList;
CircularQueue recentQueue;
BST errorStats;
UndoStack undoStack;
KMP kmp;

/**
 * 字符串查找函数：在字符串中查找字符
 * 
 * 实现方法：顺序遍历字符串，从startPos开始查找字符ch
 * 
 * @param str 要搜索的字符串
 * @param ch 要查找的字符
 * @param startPos 起始位置（默认0）
 * @return 找到的位置，未找到返回string::npos
 */
size_t findChar(const string& str, char ch, size_t startPos = 0) {
    for (size_t i = startPos; i < str.length(); i++) {
        if (str[i] == ch) {
            return i;
        }
    }
    return string::npos;
}

/**
 * 解析日志行
 * 格式：[时间戳] 级别 消息内容
 * 示例：[2025-01-15 10:32:45] ERROR Database Connection timeout
 */
bool parseLogLine(const string& line, LogEntry& entry) {
    if (line.empty()) {
        return false;
    }
    
    // 保存原始行
    entry.original = line;
    
    // 查找第一个']'（时间戳结束位置）
    size_t pos1 = findChar(line, ']');
    if (pos1 == string::npos || pos1 < 2) {
        return false;
    }
    
    // 提取时间戳（跳过'['）
    entry.timestamp = line.substr(1, pos1 - 1);
    if (entry.timestamp.empty()) {
        return false;
    }
    
    // 跳过']'和空格，找到级别开始位置
    size_t levelStart = pos1 + 1;
    while (levelStart < line.length() && line[levelStart] == ' ') {
        levelStart++;
    }
    if (levelStart >= line.length()) {
        return false;
    }
    
    // 查找级别结束位置（下一个空格或行尾）
    size_t levelEnd = levelStart;
    while (levelEnd < line.length() && line[levelEnd] != ' ') {
        levelEnd++;
    }
    
    // 提取级别
    entry.level = line.substr(levelStart, levelEnd - levelStart);
    if (entry.level.empty()) {
        return false;
    }
    
    // 跳过级别后的空格，找到消息开始位置
    size_t msgStart = levelEnd;
    while (msgStart < line.length() && line[msgStart] == ' ') {
        msgStart++;
    }
    
    // 提取消息内容
    if (msgStart < line.length()) {
        entry.message = line.substr(msgStart);
        
        // 从消息的第一部分提取模块名（第一个空格之前的部分）
        size_t moduleEnd = msgStart;
        while (moduleEnd < line.length() && line[moduleEnd] != ' ') {
            moduleEnd++;
        }
        if (moduleEnd > msgStart) {
            entry.module = line.substr(msgStart, moduleEnd - msgStart);
        } else {
            entry.module = "";
        }
    } else {
        entry.message = "";
        entry.module = "";
    }
    
    return true;
}

/**
 * 将时间戳字符串转换为可比较的格式
 * 
 * 实现方法：遍历字符串，将下划线替换为空格
 * 输入格式：YYYY-MM-DD HH:MM:SS 或 YYYY-MM-DD_HH:MM:SS
 * 输出格式：YYYY-MM-DD HH:MM:SS（统一格式，便于字符串比较）
 * 
 * 时间戳比较原理：由于时间格式固定，字符串比较即可得到正确的时间顺序
 */
string normalizeTimestamp(const string& timestamp) {
    string normalized = timestamp;
    // 将下划线替换为空格，统一格式
    for (size_t i = 0; i < normalized.length(); i++) {
        if (normalized[i] == '_') {
            normalized[i] = ' ';
        }
    }
    return normalized;
}

/**
 * LOAD命令：加载日志文件
 */
void handleLoad(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }
    
    // 清空现有数据
    logList.clear();
    recentQueue.clear();
    errorStats.clear();
    undoStack.clear();
    
    string line;
    int count = 0;
    
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        
        LogEntry entry;
        if (parseLogLine(line, entry)) {
            // 插入链表
            ListNode* node = logList.insertTail(entry);
            
            // 插入循环队列
            recentQueue.enqueue(node);
            
            // 如果是ERROR级别，更新BST
            if (entry.level == "ERROR") {
                errorStats.insert(entry.module);
            }
            
            count++;
        }
    }
    
    file.close();
    cout << "Loaded " << count << " entries" << endl;
}

/**
 * FILTER命令：时间窗口查询
 * 
 * 性能优化：直接遍历链表节点，避免O(n²)复杂度
 */
void handleFilter(const string& startTime, const string& endTime) {
    string start = normalizeTimestamp(startTime);
    string end = normalizeTimestamp(endTime);
    
    // 直接遍历链表节点，避免O(n²)复杂度
    // 从第一个实际节点开始，遍历固定次数（链表大小）
    ListNode* current = logList.getHead();
    int listSize = logList.getSize();
    
    for (int i = 0; i < listSize && current != nullptr; i++) {
        string ts = normalizeTimestamp(current->data.timestamp);
        if (ts >= start && ts <= end) {
            cout << current->data.original << endl;
        }
        current = current->next;
    }
}

/**
 * SEARCH命令：关键词搜索
 * 
 * 实现方法：
 * 1. 使用固定大小数组存储匹配的节点指针
 * 2. 直接遍历链表的所有节点，对每个节点的消息内容使用KMP算法搜索关键词
 * 3. 如果KMP算法匹配成功，将节点指针存入数组
 * 4. 输出匹配数量和所有匹配的日志原文
 * 
 * 数据结构使用：固定大小数组matches[MAX_MATCHES]，存储ListNode*指针
 * 性能优化：直接遍历链表节点，避免O(n²)复杂度
 */
void handleSearch(const string& keyword) {
    const int MAX_MATCHES = 50000;  // 最多50000个匹配
    ListNode* matches[MAX_MATCHES];  // 固定大小数组存储匹配节点指针
    int matchCount = 0;
    
    // 直接遍历链表节点，避免O(n²)复杂度
    // 从第一个实际节点开始，遍历固定次数（链表大小）
    ListNode* current = logList.getHead();
    int listSize = logList.getSize();
    
    for (int i = 0; i < listSize && current != nullptr && matchCount < MAX_MATCHES; i++) {
        // 使用KMP算法在消息内容中搜索关键词（大小写敏感）
        if (kmp.contains(current->data.message, keyword)) {
            matches[matchCount++] = current;
        }
        current = current->next;
    }
    
    cout << "Found " << matchCount << " match(es)" << endl;
    for (int i = 0; i < matchCount; i++) {
        cout << matches[i]->data.original << endl;
    }
}

/**
 * 模块错误统计结构
 * 用于STATS命令的排序操作
 */
struct ModuleError {
    string module;
    int errorCount;
    
    ModuleError() : module(""), errorCount(0) {}
    ModuleError(const string& mod, int count) : module(mod), errorCount(count) {}
};

/**
 * 比较函数：定义排序规则
 * 
 * 排序规则：
 * 1. 首先按错误数从高到低排序（errorCount降序）
 * 2. 如果错误数相同，按模块名字典序排序（module升序）
 */
bool compareModuleError(const ModuleError& a, const ModuleError& b) {
    if (a.errorCount != b.errorCount) {
        return a.errorCount > b.errorCount;  // 错误数从高到低
    }
    return a.module < b.module;  // 字典序（升序）
}

/**
 * 快速排序算法实现
 * 
 * 快速排序原理：
 * 1. 选择基准元素（pivot），将数组分为两部分
 * 2. 左边：所有小于等于基准的元素
 * 3. 右边：所有大于基准的元素
 * 4. 递归排序左右两部分
 * 
 * 实现步骤：
 * 1. 选择中间元素作为基准，移到末尾
 * 2. 分区：遍历数组，将小于基准的元素移到左边
 * 3. 将基准元素放到正确位置（分区点）
 * 4. 递归排序左右两部分
 * 
 * 时间复杂度：平均O(n log n)，最坏O(n²)
 */
void quickSort(ModuleError* arr, int left, int right) {
    if (left >= right) {
        return;  // 递归终止条件：区间长度<=1
    }
    
    // 选择中间元素作为基准
    int pivot = (left + right) / 2;
    ModuleError pivotValue = arr[pivot];
    
    // 将基准元素移到末尾，便于分区操作
    ModuleError temp = arr[pivot];
    arr[pivot] = arr[right];
    arr[right] = temp;
    
    // 分区：将所有小于等于基准的元素移到左边
    int i = left;  // i指向下一个放置小元素的位置
    for (int j = left; j < right; j++) {
        if (compareModuleError(arr[j], pivotValue)) {
            // arr[j]在pivotValue前面（根据比较函数）
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
        }
    }
    
    // 将基准元素放到正确位置（分区点i）
    temp = arr[i];
    arr[i] = arr[right];
    arr[right] = temp;
    
    // 递归排序左右两部分
    quickSort(arr, left, i - 1);   // 排序左半部分
    quickSort(arr, i + 1, right);  // 排序右半部分
}

/**
 * STATS命令：模块错误统计
 * 
 * 实现方法：
 * 1. 使用BST的中序遍历获取所有模块及其错误数（按模块名字典序）
 * 2. 过滤errorCount>0的模块
 * 3. 使用快速排序按错误数降序、模块名升序排序
 * 4. 输出排序结果
 * 
 * 数据结构使用：
 * - BST的中序遍历结果存储在ModuleErrorPair数组中
 * - 排序使用固定大小数组ModuleError[MAX_MODULES]
 * - 快速排序算法实现排序功能
 */
void handleStats() {
    const int MAX_MODULES = 1000;
    ModuleErrorPair tempResults[MAX_MODULES];  // 存储BST中序遍历结果
    
    // 获取所有模块及其错误数（中序遍历BST，结果按模块名字典序）
    int count = errorStats.inorder(tempResults);
    
    // 转换为ModuleError数组，过滤errorCount>0的模块
    ModuleError results[MAX_MODULES];
    int validCount = 0;
    for (int i = 0; i < count; i++) {
        if (tempResults[i].errorCount > 0) {
            results[validCount] = ModuleError(tempResults[i].module, tempResults[i].errorCount);
            validCount++;
        }
    }
    
    // 使用快速排序：按错误数从高到低，相同则按模块名字典序
    if (validCount > 0) {
        quickSort(results, 0, validCount - 1);
    }
    
    // 输出结果
    for (int i = 0; i < validCount; i++) {
        cout << results[i].module << ": " << results[i].errorCount << " errors" << endl;
    }
}

/**
 * DELETE命令：删除指定行号的日志
 */
void handleDelete(int lineNum) {
    ListNode* node = logList.getNodeByLine(lineNum);
    if (node == nullptr) {
        cout << "Error: Line " << lineNum << " not found" << endl;
        return;
    }
    
    // 在删除前保存状态到栈
    undoStack.push(logList, recentQueue, errorStats);
    
    // 如果是ERROR级别，更新BST
    if (node->data.level == "ERROR") {
        errorStats.decrease(node->data.module);
    }
    
    // 从循环队列中移除
    recentQueue.removeNode(node);
    
    // 从链表中删除
    logList.deleteNode(node);
    delete node;
    
    cout << "Deleted entry " << lineNum << endl;
}

/**
 * UNDO命令：撤销上一次DELETE操作
 */
void handleUndo() {
    LinkedList restoredList;
    CircularQueue restoredQueue;
    BST restoredBST;
    
    if (undoStack.pop(restoredList, restoredQueue, restoredBST)) {
        logList = restoredList;
        recentQueue = restoredQueue;
        errorStats = restoredBST;
        cout << "Undo successful" << endl;
    } else {
        cout << "No more undo" << endl;
    }
}

/**
 * RECENT命令：输出最近N条日志
 */
void handleRecent(int n) {
    // 限制n的范围：0 <= n <= 1000
    if (n < 0) {
        n = 0;
    }
    if (n > 1000) {
        n = 1000;
    }
    
    // 不超过队列中的实际数量
    int queueCount = recentQueue.getCount();
    if (n > queueCount) {
        n = queueCount;
    }
    
    for (int i = 0; i < n; i++) {
        ListNode* node = recentQueue.getAt(i);
        if (node != nullptr) {
            cout << node->data.original << endl;
        }
    }
}

/**
 * 将字符串转换为小写
 * 
 * 实现方法：遍历字符串，将大写字母（A-Z）转换为小写字母（a-z）
 * 转换公式：小写 = 大写 - 'A' + 'a'
 */
string toLower(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] - 'A' + 'a';  // ASCII码转换
        }
    }
    return result;
}

/**
 * 分割字符串
 * 
 * 实现方法：顺序遍历字符串，遇到分隔符时保存当前token，继续处理下一个token
 * 
 * @param str 要分割的字符串
 * @param delimiter 分隔符（通常是空格）
 * @param tokens 输出的token数组（固定大小数组）
 * @param maxTokens 最大token数量
 * @return 实际token数量
 */
int split(const string& str, char delimiter, string* tokens, int maxTokens) {
    int tokenCount = 0;
    string currentToken;
    
    for (size_t i = 0; i < str.length() && tokenCount < maxTokens; i++) {
        if (str[i] == delimiter) {
            // 遇到分隔符，保存当前token（如果非空），开始新token
            // 跳过连续的分隔符，不产生空token
            if (!currentToken.empty() || tokenCount > 0) {
                tokens[tokenCount++] = currentToken;
                currentToken.clear();
            }
        } else {
            currentToken += str[i];  // 将字符添加到当前token
        }
    }
    
    // 添加最后一个token（如果非空）
    if (tokenCount < maxTokens && !currentToken.empty()) {
        tokens[tokenCount++] = currentToken;
    }
    
    return tokenCount;
}

/**
 * 主函数：交互式命令处理
 */
int main() {
    string command;
    
    while (true) {
        cout << "> ";
        if (!getline(cin, command)) {
            break;
        }
        
        if (command.empty()) {
            continue;
        }
        
        // 转换为小写以便比较（命令不区分大小写）
        string cmdLower = toLower(command);
        
        // 分割命令和参数（使用固定大小数组存储token）
        const int MAX_TOKENS = 20;  // 命令参数最多20个
        string tokens[MAX_TOKENS];  // 固定大小数组存储命令和参数
        int tokenCount = split(command, ' ', tokens, MAX_TOKENS);
        
        if (tokenCount == 0) {
            continue;
        }
        
        string cmd = toLower(tokens[0]);
        
        if (cmd == "exit") {
            break;
        } else if (cmd == "load") {
            if (tokenCount < 2) {
                cout << "Error: Missing filename" << endl;
                continue;
            }
            handleLoad(tokens[1]);
        } else if (cmd == "filter") {
            if (tokenCount < 3) {
                cout << "Error: Missing time parameters" << endl;
                continue;
            }
            handleFilter(tokens[1], tokens[2]);
        } else if (cmd == "search") {
            if (tokenCount < 2) {
                cout << "Error: Missing keyword" << endl;
                continue;
            }
            // 关键词包含空格时，合并多个token
            string keyword = tokens[1];
            for (int i = 2; i < tokenCount; i++) {
                keyword += " " + tokens[i];
            }
            handleSearch(keyword);
        } else if (cmd == "stats") {
            handleStats();
        } else if (cmd == "delete") {
            if (tokenCount < 2) {
                cout << "Error: Missing line number" << endl;
                continue;
            }
            try {
                int lineNum = stoi(tokens[1]);
                if (lineNum < 1) {
                    cout << "Error: Invalid line number" << endl;
                    continue;
                }
                handleDelete(lineNum);
            } catch (...) {
                cout << "Error: Invalid line number" << endl;
            }
        } else if (cmd == "undo") {
            handleUndo();
        } else if (cmd == "recent") {
            if (tokenCount < 2) {
                cout << "Error: Missing count" << endl;
                continue;
            }
            try {
                int n = stoi(tokens[1]);
                handleRecent(n);
            } catch (...) {
                cout << "Error: Invalid count" << endl;
            }
        } else {
            cout << "Error: Unknown command" << endl;
        }
    }
    
    return 0;
}

