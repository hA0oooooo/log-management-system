#ifndef BST_H
#define BST_H

#include <string>

/**
 * 模块错误统计结构
 * 
 * 用于BST中序遍历结果和STATS命令的排序操作
 * 包含模块名（module）和错误计数（errorCount）两个字段
 */
struct ModuleErrorPair {
    std::string module;
    int errorCount;
    
    ModuleErrorPair() : module(""), errorCount(0) {}
    ModuleErrorPair(const std::string& mod, int count) : module(mod), errorCount(count) {}
};

/**
 * 二叉搜索树节点
 * 用于统计各模块的ERROR数量
 */
struct BSTNode {
    std::string module;  // 模块名（key）
    int errorCount;      // ERROR计数（value）
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(const std::string& mod) 
        : module(mod), errorCount(1), left(nullptr), right(nullptr) {}
};

/**
 * 二叉搜索树类
 * key=模块名，value=ERROR计数
 */
class BST {
private:
    BSTNode* root;
    
    /**
     * 递归插入节点
     * @param node 当前节点
     * @param module 模块名
     * @return 新节点或更新后的节点
     */
    BSTNode* insertRecursive(BSTNode* node, const std::string& module);
    
    /**
     * 递归查找节点
     * @param node 当前节点
     * @param module 模块名
     * @return 找到的节点指针，不存在返回nullptr
     */
    BSTNode* findRecursive(BSTNode* node, const std::string& module) const;
    
    /**
     * 递归中序遍历，收集结果
     * @param node 当前节点
     * @param results 结果数组（模块名和错误数的对）
     * @param index 当前索引（引用传递，用于递增）
     * @param maxResults 结果数组的最大大小
     */
    void inorderRecursive(BSTNode* node, 
                          ModuleErrorPair* results, 
                          int& index,
                          int maxResults) const;
    
    /**
     * 递归删除树
     * @param node 当前节点
     */
    void destroyRecursive(BSTNode* node);
    
    
public:
    BST();
    ~BST();
    
    /**
     * 拷贝构造函数（深拷贝）
     */
    BST(const BST& other);

    /**
     * 赋值运算符（深拷贝）
     */
    BST& operator=(const BST& other);
    
    /**
     * 插入或更新模块的ERROR计数
     * @param module 模块名
     */
    void insert(const std::string& module);
    
    /**
     * 减少模块的ERROR计数（删除日志时调用）
     * @param module 模块名
     */
    void decrease(const std::string& module);
    
    /**
     * 查找模块的ERROR计数
     * @param module 模块名
     * @return ERROR数量，不存在返回0
     */
    int find(const std::string& module) const;
    
    /**
     * 中序遍历，返回所有模块及其ERROR数量
     * 结果按模块名字典序排列
     * @param results 结果数组（至少1000个元素）
     * @return 实际返回的元素数量
     */
    int inorder(ModuleErrorPair* results) const;
    
    /**
     * 清空树
     */
    void clear();
    
    /**
     * 深拷贝树
     * @return 新的BST对象
     */
    BST deepCopy() const;
    
private:
    /**
     * 深拷贝节点
     * @param node 要拷贝的节点
     * @return 新节点指针
     */
    BSTNode* copyNode(BSTNode* node) const;
};

#endif // BST_H

