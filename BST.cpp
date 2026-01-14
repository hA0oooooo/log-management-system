#include "BST.h"

/**
 * 二叉搜索树构造函数
 * 初始化root为nullptr，表示空树
 */
BST::BST() : root(nullptr) {}

/**
 * 二叉搜索树析构函数
 * 递归删除整棵树的所有节点
 */
BST::~BST() {
    destroyRecursive(root);
}

/**
 * 二叉搜索树拷贝构造函数（深拷贝）
 * 递归复制整棵树，创建新的节点
 */
BST::BST(const BST& other) {
    root = copyNode(other.root);
}

/**
 * 二叉搜索树赋值运算符（深拷贝）
 * 先销毁当前树，再复制原树
 */
BST& BST::operator=(const BST& other) {
    if (this != &other) {
        destroyRecursive(root);
        root = copyNode(other.root);
    }
    return *this;
}

/**
 * 递归插入节点（BST插入操作的递归实现）
 * 
 * 二叉搜索树的插入规则：
 * - 如果node为nullptr，创建新节点
 * - 如果module < node->module，递归插入左子树
 * - 如果module > node->module，递归插入右子树
 * - 如果module == node->module，模块已存在，errorCount++
 * 
 * BST的性质：左子树所有节点的key < 根节点key < 右子树所有节点的key
 */
BSTNode* BST::insertRecursive(BSTNode* node, const std::string& module) {
    if (node == nullptr) {
        return new BSTNode(module);  // 创建新节点，errorCount初始化为1
    }
    
    if (module < node->module) {
        // 模块名小于当前节点，插入左子树
        node->left = insertRecursive(node->left, module);
    } else if (module > node->module) {
        // 模块名大于当前节点，插入右子树
        node->right = insertRecursive(node->right, module);
    } else {
        // 模块名相等，模块已存在，增加错误计数
        node->errorCount++;
    }
    
    return node;
}

/**
 * 插入模块（公共接口）
 * 调用递归插入函数，从根节点开始插入
 */
void BST::insert(const std::string& module) {
    root = insertRecursive(root, module);
}

/**
 * 递归查找节点（BST查找操作的递归实现）
 * 
 * 二叉搜索树的查找规则：
 * - 如果node为nullptr，未找到，返回nullptr
 * - 如果module < node->module，在左子树中查找
 * - 如果module > node->module，在右子树中查找
 * - 如果module == node->module，找到，返回该节点
 * 
 * 时间复杂度：平均O(log n)，最坏O(n)（树退化为链表）
 */
BSTNode* BST::findRecursive(BSTNode* node, const std::string& module) const {
    if (node == nullptr) {
        return nullptr;
    }
    
    if (module < node->module) {
        return findRecursive(node->left, module);  // 在左子树中查找
    } else if (module > node->module) {
        return findRecursive(node->right, module);  // 在右子树中查找
    } else {
        return node;  // 找到，返回节点
    }
}

/**
 * 查找模块的错误计数
 * 调用递归查找函数，返回找到的节点的errorCount，未找到返回0
 */
int BST::find(const std::string& module) const {
    BSTNode* node = findRecursive(root, module);
    return (node != nullptr) ? node->errorCount : 0;
}

/**
 * 减少模块的错误计数
 * 查找模块对应的节点，如果找到且errorCount>0，则减1
 * 用于DELETE命令时更新BST
 */
void BST::decrease(const std::string& module) {
    BSTNode* node = findRecursive(root, module);
    if (node != nullptr && node->errorCount > 0) {
        node->errorCount--;
    }
}

/**
 * 递归中序遍历（BST中序遍历的递归实现）
 * 
 * 中序遍历的顺序：左子树 -> 根节点 -> 右子树
 * 对于BST，中序遍历结果按key的字典序排列（从小到大）
 * 
 * 实现步骤：
 * 1. 递归遍历左子树
 * 2. 访问根节点（如果errorCount>0，添加到结果数组）
 * 3. 递归遍历右子树
 * 
 * 用于STATS命令：按模块名字典序收集所有模块的错误计数
 * 
 * @param maxResults 结果数组的最大大小
 */
void BST::inorderRecursive(BSTNode* node, 
                           ModuleErrorPair* results, 
                           int& index,
                           int maxResults) const {
    if (node == nullptr || index >= maxResults) {
        return;
    }
    
    inorderRecursive(node->left, results, index, maxResults);  // 遍历左子树
    if (node->errorCount > 0 && index < maxResults) {
        // 访问根节点：只输出errorCount>0的模块
        results[index] = ModuleErrorPair(node->module, node->errorCount);
        index++;
    }
    inorderRecursive(node->right, results, index, maxResults);  // 遍历右子树
}

/**
 * 中序遍历（公共接口）
 * 从根节点开始中序遍历，收集所有模块及其错误计数
 * 返回实际收集的元素数量
 */
int BST::inorder(ModuleErrorPair* results) const {
    const int MAX_RESULTS = 1000;  // 最大结果数量
    int index = 0;
    inorderRecursive(root, results, index, MAX_RESULTS);
    return index;
}

/**
 * 递归删除树（后序遍历删除）
 * 
 * 后序遍历顺序：左子树 -> 右子树 -> 根节点
 * 删除顺序：先删除子节点，再删除父节点
 * 
 * 实现步骤：
 * 1. 递归删除左子树
 * 2. 递归删除右子树
 * 3. 删除当前节点
 */
void BST::destroyRecursive(BSTNode* node) {
    if (node != nullptr) {
        destroyRecursive(node->left);   // 删除左子树
        destroyRecursive(node->right);  // 删除右子树
        delete node;                    // 删除根节点
    }
}


/**
 * 清空树
 * 递归删除所有节点，root置为nullptr
 */
void BST::clear() {
    destroyRecursive(root);
    root = nullptr;
}

/**
 * 递归复制节点（深拷贝单个节点及其子树）
 * 
 * 实现步骤：
 * 1. 如果node为nullptr，返回nullptr
 * 2. 创建新节点，复制module和errorCount
 * 3. 递归复制左子树
 * 4. 递归复制右子树
 * 5. 返回新节点
 * 
 * 用于深拷贝整个BST
 */
BSTNode* BST::copyNode(BSTNode* node) const {
    if (node == nullptr) {
        return nullptr;
    }
    
    BSTNode* newNode = new BSTNode(node->module);  // 创建新节点
    newNode->errorCount = node->errorCount;        // 复制错误计数
    newNode->left = copyNode(node->left);          // 递归复制左子树
    newNode->right = copyNode(node->right);        // 递归复制右子树
    return newNode;
}

/**
 * 深拷贝整棵树
 *
 * 实现方法：
 * 1. 创建新的空BST
 * 2. 调用copyNode递归复制根节点及其所有子树
 * 3. 返回新BST
 *
 * 用于UNDO操作时保存BST状态
 * 注意：功能与拷贝构造函数相同，提供显式深拷贝语义
 */
BST BST::deepCopy() const {
    BST newBST;
    newBST.root = copyNode(root);
    return newBST;
}

