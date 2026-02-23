/**
 * sqlite_impl.h - SQLite数据库实现
 *
 * 测试场景：
 * - 深层实现头文件
 * - 父目录引用 ../database.h
 * - 多层公共目录引用 (4层)
 */

#ifndef SRC_MODULES_STORAGE_IMPL_SQLITE_IMPL_H
#define SRC_MODULES_STORAGE_IMPL_SQLITE_IMPL_H

#include "../database.h"                     // 父目录

#include "../../../common/macros.h"       // 公共宏 (3层)
#include "../../../common/constants.h"    // 公共常量 (3层)

#include <string>
#include <unordered_map>
#include <memory>

namespace mylib {
namespace storage {

/**
 * SqliteDatabase - SQLite数据库实现
 */
class SqliteDatabase : public Database {
public:
    SqliteDatabase();
    ~SqliteDatabase() override;

    MYLIB_DISALLOW_COPY_AND_MOVE(SqliteDatabase);

    // Database 接口实现
    Result<void> open(const std::string& connection_string) override;
    Result<void> close() override;
    bool isOpen() const override;

    Result<QueryResult> execute(const std::string& sql) override;
    Result<QueryResult> query(const std::string& sql) override;

    Result<void> prepare(const std::string& name,
                        const std::string& sql) override;
    Result<QueryResult> executePrepared(
        const std::string& name,
        const std::vector<Value>& params) override;

    Result<void> beginTransaction() override;
    Result<void> commit() override;
    Result<void> rollback() override;

    // SQLite 特有方法
    int64_t getLastRowId() const;
    int getChangesCount() const;
    std::string getErrorMessage() const;

    // 备份/恢复
    Result<void> backup(const std::string& dest_path);
    Result<void> restore(const std::string& src_path);

    // 配置
    void setBusyTimeout(int timeout_ms);
    void enableForeignKeys(bool enable);

private:
    Result<QueryResult> executeInternal(const std::string& sql,
                                        bool expect_results);

    class Impl;
    std::unique_ptr<Impl> impl_;

    std::unordered_map<std::string, std::string> prepared_statements_;
    bool is_open_;
    bool in_transaction_;
};

/**
 * SqliteStatement - 预处理语句包装
 */
class SqliteStatement {
public:
    SqliteStatement();
    ~SqliteStatement();

    MYLIB_DISALLOW_COPY_AND_MOVE(SqliteStatement);

    Result<void> prepare(void* db, const std::string& sql);
    Result<void> bind(int index, const Value& value);
    Result<void> bindAll(const std::vector<Value>& values);

    Result<bool> step();  // true = 有数据, false = 完成
    Result<void> reset();

    int getColumnCount() const;
    std::string getColumnName(int index) const;
    Value getColumnValue(int index) const;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace storage
}  // namespace mylib

#endif  // SRC_MODULES_STORAGE_IMPL_SQLITE_IMPL_H
