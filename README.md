# Log Management System

### 编译命令

在WSL2环境中，项目目录下执行：
```
$ make
```

执行make命令后，Makefile会按以下步骤编译：

1. 使用g++编译器（-std=c++11标准）分别编译各个.cpp源文件，生成对应的.o目标文件：
   - main.cpp -> main.o
   - LinkedList.cpp -> LinkedList.o
   - CircularQueue.cpp -> CircularQueue.o
   - BST.cpp -> BST.o
   - KMP.cpp -> KMP.o
   - UndoStack.cpp -> UndoStack.o

2. 将所有.o目标文件链接生成可执行文件loganalyzer：
   - loganalyzer是由main.o链接其他所有.o文件生成的最终可执行程序
   - 名称"loganalyzer"在Makefile中通过TARGET变量定义

清理编译文件：
```
$ make clean
```

### 运行方法

##### 交互模式运行

程序启动后进入交互模式，显示"> "提示符，等待用户输入命令：
```
$ ./loganalyzer
> 
```

命令不区分大小写，支持以下8个命令：
- **LOAD** `<filename>` - 加载日志文件
- **FILTER** `<start_time>` `<end_time>` - 按时间窗口过滤日志
- **SEARCH** `<keyword>` - 搜索包含关键词的日志
- **STATS** - 显示各模块的错误统计
- **DELETE** `<line_number>` - 删除指定行号的日志
- **UNDO** - 撤销上一次DELETE操作
- **RECENT** `<n>` - 显示最近n条日志（最多1000条）
- **EXIT** - 退出程序

##### 使用测试文件进行测试

项目提供了多个测试文件，位于 `test/` 目录下。测试文件包含不同格式和规模的日志数据，用于验证系统的各项功能。

**日志格式说明**：

日志文件采用标准格式：`[时间戳] 级别 消息内容`
- 时间戳格式：`YYYY-MM-DD HH:MM:SS` 或 `YYYY-MM-DD_HH:MM:SS`
- 级别：INFO、WARN、ERROR（无方括号）
- 消息内容：第一个单词作为模块名，后续为具体消息

**测试文件列表**：

- `test1.txt` - 基础功能测试，包含10条不同级别的日志
- `test3.txt` - 大规模数据测试，包含50000条日志（约5MB）
- `empty.txt` - 空文件测试（0行）
- `single.txt` - 单行文件测试（1行）
- `large.txt` - 循环队列溢出测试，包含2000条日志
- `kmp_test.txt` - KMP算法正确性测试
- `consistency.txt` - 数据一致性测试，包含20条日志

**测试用例**：

1. **用例1：基本功能测试**（使用test1.txt）
   ```
   > LOAD test/test1.txt
   Loaded 10 entries
   
   > STATS
   Database: 3 errors
   Network: 2 errors
   
   > SEARCH failed
   Found 1 match(es)
   [2025-01-15 10:00:01] ERROR Database Connection failed
   
   > FILTER 2025-01-15_10:00:02 2025-01-15_10:00:04
   [2025-01-15 10:00:02] WARN Auth Token missing
   [2025-01-15 10:00:03] ERROR Database Timeout
   [2025-01-15 10:00:04] INFO Network Request OK
   
   > RECENT 3
   [2025-01-15 10:00:07] INFO Auth Login success
   [2025-01-15 10:00:08] ERROR Network Packet lost
   [2025-01-15 10:00:09] INFO Database Query OK
   ```

2. **用例2：DELETE和UNDO测试**
   ```
   > DELETE 2
   Deleted entry 2
   
   > STATS
   Database: 2 errors
   Network: 2 errors
   
   > UNDO
   Undo successful
   
   > STATS
   Database: 3 errors
   Network: 2 errors
   ```

3. **用例3：大文件与性能测试**（使用test3.txt）
   - 要求：LOAD test/test3.txt 完成时间 < 3秒，内存使用 < 200MB
   - SEARCH timeout 完成时间 < 1秒
   - RECENT 1000 完成时间 < 0.5秒

4. **用例4：边界情况测试**

   4.1 空文件（使用empty.txt）
   ```
   > LOAD test/empty.txt
   Loaded 0 entries
   
   > STATS
   （无输出）
   
   > SEARCH test
   Found 0 match(es)
   ```

   4.2 单行文件（使用single.txt）
   ```
   > LOAD test/single.txt
   > DELETE 1
   > UNDO
   > STATS
   Test: 1 errors
   ```

   4.3 循环队列溢出（使用large.txt）
   ```
   > LOAD test/large.txt
   > RECENT 1000
   （输出最后1000行，行号1001-2000）
   ```

   4.4 无匹配搜索
   ```
   > SEARCH nonexistent_keyword_12345
   Found 0 match(es)
   ```

   4.5 时间范围无结果
   ```
   > FILTER 1999-01-01_00:00:00 1999-12-31_23:59:59
   （无输出）
   ```

5. **用例5：KMP正确性测试**（使用kmp_test.txt）
   ```
   > LOAD test/kmp_test.txt
   
   > SEARCH ababa
   Found 2 match(es)
   [2025-01-15 10:00:00] INFO Test ababcababa
   [2025-01-15 10:00:01] INFO Test abababab
   
   > SEARCH aaa
   Found 1 match(es)
   [2025-01-15 10:00:02] INFO Test aaaaa
   
   > SEARCH abc
   Found 2 match(es)
   [2025-01-15 10:00:00] INFO Test ababcababa
   [2025-01-15 10:00:03] INFO Test abcabc
   ```

6. **用例6：状态一致性测试**（使用consistency.txt）
   ```
   > LOAD test/consistency.txt
   > DELETE 5
   > FILTER 2025-01-15_10:00:00 2025-01-15_23:59:59
   （输出19行，不含第5行）
   
   > STATS
   Database: 9 errors
   
   > RECENT 20
   （输出最后19行，循环队列正确更新）
   ```

### 数据结构设计简述

本系统将经典数据结构与算法应用于日志管理业务场景，实现了高效、可靠的日志分析功能。每个数据结构都针对特定的业务需求进行优化设计。

##### LogEntry.h - 日志实体模型

业务场景：日志管理系统的基础数据单元，代表一条完整的日志记录。

数据结构设计：定义日志条目的基本数据结构，包含时间戳、级别（INFO/WARN/ERROR）、模块名、消息内容和原始日志行。这是所有日志处理的基础数据单元，作为LinkedList中节点的数据部分。

业务价值：标准化的日志格式解析，支持后续的过滤、搜索、统计等操作。原始日志行的保存确保了数据的完整性和可追溯性。

##### LinkedList.h / LinkedList.cpp - 日志存储核心

业务场景：系统需要按加载顺序存储所有日志条目，支持按行号快速访问和删除操作。在日志分析中，保持日志的原始顺序对于时间序列分析和问题追踪至关重要。

数据结构设计：双向链表的完整实现，用于存储所有日志条目。使用哨兵节点（head和tail）简化边界处理，节点包含前驱和后继指针。支持头插、尾插、按行号删除、按行号查找等操作。链表维护size字段，支持O(1)获取大小。深拷贝功能确保UNDO操作时状态独立性。所有日志条目按LOAD顺序存储在链表中，行号从1开始。

业务价值：日志数量未知，链表支持动态扩展，无需预先分配空间；双向链表保持日志的加载顺序，便于按时间序列分析；DELETE命令需要删除指定行号日志，链表支持O(1)删除操作；深拷贝机制支持UNDO操作，满足误删恢复的业务需求。

##### CircularQueue.h / CircularQueue.cpp - 最近日志缓存

业务场景：用户经常需要查看最近访问的日志，这是日志分析中的高频操作。系统需要快速访问最近1000条日志，同时避免内存无限增长。

数据结构设计：循环队列的实现，固定大小1000的数组，使用front和rear指针管理循环边界，count字段记录当前元素数量。队列满时自动覆盖最旧的元素（队头）。removeNode操作通过原地移动实现：找到目标节点后，将该节点后的所有元素前移一位，清空最后一个位置，更新rear指针和count。队列存储指向链表节点的指针（不存储数据副本），用于RECENT命令访问最近1000条日志。遍历顺序从旧到新（front到rear）。

业务价值：固定大小队列防止内存无限增长，适合处理大规模日志；O(1)的入队和出队操作，快速响应RECENT命令；FIFO策略自动淘汰最旧日志，符合"最近访问"的业务语义；存储节点指针而非数据副本，节省内存并保持数据一致性。

##### BST.h / BST.cpp - 模块错误统计索引

业务场景：系统需要快速统计各模块的错误数量，并按模块名排序输出。在日志分析中，错误统计是诊断系统问题的关键指标，需要支持高效的查询和排序。

数据结构设计：二叉搜索树的实现，以模块名为key，ERROR计数为value。只统计ERROR级别日志，忽略INFO和WARN。支持插入、查找、删除计数、中序遍历。中序遍历结果按模块名字典序排列，为STATS命令提供数据基础。深拷贝时递归复制整棵树，确保UNDO操作时BST状态独立。每个模块对应一个BSTNode，包含模块名和错误计数。

业务价值：BST的O(log n)查找和插入性能，支持高效的错误计数更新；中序遍历天然按字典序输出，满足STATS命令的排序需求；每个模块独立统计，便于定位问题模块；LOAD时只更新ERROR级别日志，减少不必要的计算开销。

##### KMP.h / KMP.cpp - 高效文本搜索引擎

业务场景：用户需要在大量日志中搜索包含特定关键词的条目。这是日志分析中最常用的功能之一，需要处理大规模文本匹配，性能要求高。

数据结构设计：KMP字符串匹配算法的完整实现，实现了next数组计算和主搜索过程。使用固定大小数组存储next数组和匹配结果。支持在文本中查找所有匹配位置。contains函数通过search函数实现，只查找一次匹配（maxResults=1）即可判断是否包含。next数组计算采用改进算法：当pattern[j]==pattern[k]时，next[j]=next[k]，利用已计算的next值减少重复比较，这是KMP算法的标准改进策略。文本指针不回溯，只前进，利用next数组回退模式串指针，时间复杂度O(n+m)。

业务价值：O(n+m)时间复杂度，比朴素算法的O(nm)大幅提升，适合大规模日志搜索；文本指针只前进不回溯，减少重复比较，提升搜索效率；支持多模式匹配，准确找到所有包含关键词的日志条目；固定大小数组存储，避免动态内存分配的开销。

##### UndoStack.h / UndoStack.cpp - 操作撤销机制

业务场景：用户可能误删重要日志，需要支持撤销操作。这是日志管理系统的重要安全特性，防止数据丢失。

数据结构设计：撤销栈的实现，固定大小5，存储SystemSnapshot结构（包含链表、BST、队列行号序列）。栈满时移除最旧的元素（栈底），通过元素前移实现。push时先保存队列行号（基于原始list），然后深拷贝list和BST。pop时根据行号重建队列，确保UNDO操作能完整恢复系统状态。只保存DELETE操作前的状态，其他操作不可撤销。最多支持撤销5次DELETE操作。

业务价值：支持误删恢复，保护重要日志数据；深拷贝确保撤销时完整恢复系统状态（链表、BST、队列）；固定大小栈限制历史状态数量，平衡功能与内存使用；只对DELETE操作支持撤销，符合业务逻辑（其他操作如LOAD、SEARCH无需撤销）。