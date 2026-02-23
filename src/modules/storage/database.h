/**
 * database.h - 数据库抽象接口
 *
 * 测试场景：
 * - modules 子目录头文件
 * - 子目录引用 impl/sqlite_impl.h
 * - 兄弟目录引用 ../network/connection.h
 */

#ifndef SRC_MODULES_STORAGE_DATABASE_H
#define SRC_MODULES_STORAGE_DATABASE_H

#include "../../common/macros.h"        // 公共宏 (2层)
#include "../../common/constants.h"     // 公共常量 (2层)
#include "../../../inc/mylib/types.h"   // 公开类型 (3层)

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <map>

namespace mylib {
namespace storage {

// 数据类型
enum class DataType : int {
    Null = 0,
    Integer = 1,
    Real = 2,
    Text = 3,
    Blob = 4
};

// 数据库值（简化的变体类型）
class Value {
public:
    Value() : type_(DataType::Null) {}
    explicit Value(int64_t i) : type_(DataType::Integer), int_val_(i) {}
    explicit Value(double d) : type_(DataType::Real), real_val_(d) {}
    explicit Value(const std::string& s) : type_(DataType::Text), str_val_(s) {}
    explicit Value(std::vector<uint8_t> b) : type_(DataType::Blob), blob_val_(std::move(b)) {}

    DataType type() const { return type_; }
    bool isNull() const { return type_ == DataType::Null; }

    int64_t asInt() const { return int_val_; }
    double asReal() const { return real_val_; }
    const std::string& asText() const { return str_val_; }
    const std::vector<uint8_t>& asBlob() const { return blob_val_; }

private:
    DataType type_;
    int64_t int_val_ = 0;
    double real_val_ = 0.0;
    std::string str_val_;
    std::vector<uint8_t> blob_val_;
};

// 查询结果行
using Row = std::map<std::string, Value>;

// 查询结果集
struct QueryResult {
    std::vector<std::string> columns;
    std::vector<Row> rows;
    int affected_rows = 0;
    int64_t last_insert_id = 0;

    bool empty() const { return rows.empty(); }
    size_t size() const { return rows.size(); }
};

/**
 * Database - 数据库抽象接口
 */
class Database {
public:
    virtual ~Database() = default;

    // 连接管理
    virtual Result<void> open(const std::string& connection_string) = 0;
    virtual Result<void> close() = 0;
    virtual bool isOpen() const = 0;

    // 查询执行
    virtual Result<QueryResult> execute(const std::string& sql) = 0;
    virtual Result<QueryResult> query(const std::string& sql) = 0;

    // 预处理语句
    virtual Result<void> prepare(const std::string& name,
                                 const std::string& sql) = 0;
    virtual Result<QueryResult> executePrepared(
        const std::string& name,
        const std::vector<Value>& params) = 0;

    // 事务
    virtual Result<void> beginTransaction() = 0;
    virtual Result<void> commit() = 0;
    virtual Result<void> rollback() = 0;

    // 工厂方法
    static std::unique_ptr<Database> create(const std::string& type);

protected:
    Database() = default;
    MYLIB_DISALLOW_COPY_AND_MOVE(Database);
};

/**
 * Transaction - RAII事务管理
 */
class Transaction {
public:
    explicit Transaction(Database& db);
    ~Transaction();

    MYLIB_DISALLOW_COPY_AND_MOVE(Transaction);

    void commit();
    void rollback();

private:
    Database& db_;
    bool committed_;
    bool rolled_back_;
};

}  // namespace storage
}  // namespace mylib

#endif  // SRC_MODULES_STORAGE_DATABASE_H
