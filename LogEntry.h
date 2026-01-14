#ifndef LOG_ENTRY_H
#define LOG_ENTRY_H

#include <string>

/**
 * 日志条目结构
 * 包含时间戳、级别、模块、消息内容
 */
struct LogEntry {
    std::string timestamp;  // 时间戳：YYYY-MM-DD HH:MM:SS
    std::string level;      // 级别：INFO, WARN, ERROR
    std::string module;     // 模块名
    std::string message;    // 消息内容
    std::string original;   // 原始日志行（用于输出）
    
    LogEntry() = default;
    LogEntry(const std::string& ts, const std::string& lv, 
             const std::string& mod, const std::string& msg, 
             const std::string& orig)
        : timestamp(ts), level(lv), module(mod), message(msg), original(orig) {}
};

#endif // LOG_ENTRY_H

