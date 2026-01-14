#include "KMP.h"
#include <cstring>

/**
 * 计算KMP算法的next数组
 * next数组的定义：next[j]表示pattern[0..j-1]的最长相等前后缀长度（或回退位置）
 * 使用next[0]=-1的特殊标记，表示模式串的第一个字符失配时文本指针前进
 * 
 * 算法过程：
 * 1. 初始化：next[0] = -1, j从0开始，k=-1
 * 2. 如果k==-1（初始状态）或pattern[j]==pattern[k]，则j++, k++, 计算next[j]
 * 3. 如果pattern[j]==pattern[k]，则next[j]=next[k]（利用之前计算的结果）
 *    否则next[j]=k（标准KMP的next数组值）
 * 4. 如果pattern[j]!=pattern[k]，则k回退到next[k]（利用已计算的next值）
 */
void KMP::computeNext(const std::string& pattern, int next[], int m) {
    if (m == 0) {
        return;
    }

    next[0] = -1;  // 第一个字符失配时，文本指针前进，模式指针保持在-1（会通过++变为0）
    if (m == 1) {
        return;
    }

    int j = 0;   // 当前计算位置
    int k = -1;  // 已匹配的前缀长度

    // 计算next[1]到next[m-1]
    while (j < m) {
        if (k == -1 || pattern[j] == pattern[k]) {
            j++;
            k++;
            if (j == m) {
                break;  // 已经计算完next[m-1]，避免数组越界
            }
            // 优化版本KMP next数组计算
            // 如果pattern[j]==pattern[k]，则next[j]=next[k]，否则next[j]=k
            if (pattern[j] == pattern[k]) {
                next[j] = next[k];
            } else {
                next[j] = k;
            }
        } else {
            // pattern[j]!=pattern[k]时，利用已计算的next值回退k
            k = next[k];
        }
    }
}

/**
 * KMP算法的主搜索过程
 * 算法思想：当模式串在位置j失配时，利用next数组将模式串向右滑动，文本指针不回溯
 * 
 * 过程：
 * 1. 如果j==-1（模式串第一个字符失配）或text[i]==pattern[j]，则i和j同时前进
 * 2. 如果j==m（完全匹配），记录匹配位置，然后j回退到next[m-1]继续搜索下一个匹配
 * 3. 如果text[i]!=pattern[j]，则j回退到next[j]，利用已匹配的前缀信息
 */
int KMP::search(const std::string& text, const std::string& pattern,
                int results[], int maxResults) {
    if (pattern.empty() || maxResults <= 0) {
        return 0;
    }

    int n = text.length();
    int m = pattern.length();

    if (m > n || m > MAX_PATTERN_LEN) {
        return 0;
    }

    // 计算next数组
    int next[MAX_PATTERN_LEN];
    computeNext(pattern, next, m);

    int i = 0;  // 文本索引，从0到n-1
    int j = 0;  // 模式串索引，从0到m-1，-1表示从模式串开头重新开始
    int resultCount = 0;

    // KMP主循环：文本指针i不回溯，只前进
    while (i < n && resultCount < maxResults) {
        if (j == -1 || text[i] == pattern[j]) {
            // 匹配成功或模式串开头匹配失败（j==-1），指针前进
            i++;
            j++;
            if (j == m) {
                // 完全匹配，记录匹配位置（i-m是匹配开始位置）
                results[resultCount++] = i - m;
                // 继续查找下一个匹配（允许重叠匹配）：j回退到next[m-1]，利用已匹配的前缀继续搜索
                // 例如：文本"abababa"，模式"aba"，可以找到重叠匹配位置0,2,4
                j = next[m - 1];
            }
        } else {
            // 失配：利用next数组回退模式串指针，文本指针i不回溯
            j = next[j];
        }
    }

    return resultCount;
}

/**
 * 判断文本中是否包含模式串
 * 利用search函数，但只查找一次匹配即可（maxResults=1）
 */
bool KMP::contains(const std::string& text, const std::string& pattern) {
    int tempResults[1];
    int count = search(text, pattern, tempResults, 1);
    return count > 0;
}

