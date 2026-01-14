#ifndef KMP_H
#define KMP_H

#include <string>

/**
 * KMP字符串匹配算法类
 * 
 * 功能：在文本中查找模式串的所有出现位置
 * 
 * 实现原理：
 * - 使用next数组存储模式串的最长相等前后缀信息
 * - 文本指针不回溯，只前进，利用next数组回退模式串指针
 * - 时间复杂度O(n+m)，其中n为文本长度，m为模式串长度
 * 
 * 数据结构：使用固定大小数组存储next数组和匹配结果
 */
class KMP {
private:
    static const int MAX_PATTERN_LEN = 1000;  // 最大模式串长度
    static const int MAX_RESULTS = 50000;     // 最大匹配结果数

    /**
     * 计算next数组
     * @param pattern 模式串
     * @param next 输出的next数组
     * @param m 模式串长度
     */
    void computeNext(const std::string& pattern, int next[], int m);

public:
    /**
     * 在文本中查找模式串的所有出现位置
     * @param text 文本
     * @param pattern 模式串
     * @param results 输出匹配位置数组
     * @param maxResults 最大结果数
     * @return 实际匹配数量
     */
    int search(const std::string& text, const std::string& pattern,
               int results[], int maxResults);

    /**
     * 判断文本中是否包含模式串
     * @param text 文本
     * @param pattern 模式串
     * @return true表示包含
     */
    bool contains(const std::string& text, const std::string& pattern);
};

#endif // KMP_H

