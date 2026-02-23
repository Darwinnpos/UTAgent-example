/**
 * database.cpp - 数据库抽象实现
 *
 * 测试场景：
 * - 同目录引用 database.h
 * - 子目录引用 impl/sqlite_impl.h
 * - 兄弟目录引用 ../network/connection.h (跨模块)
 * - 跨模块引用 ../../utils/logger.h (2层)
 * - 跨模块引用 ../../utils/internal/buffer.h (3层)
 * - 公共目录引用 ../../../common/ (3层)
 */

#include "database.h"                        // 同目录

#include "impl/sqlite_impl.h"                // 子目录实现

#include "../network/connection.h"           // 兄弟目录 (跨模块)

#include "../../utils/logger.h"              // 跨模块 (2层)
#include "../../utils/internal/buffer.h"     // 深层跨模块 (3层)

#include "../../common/constants.h"       // 公共常量 (2层)
#include "../../common/macros.h"          // 公共宏 (2层)

namespace mylib {
namespace storage {

// ============== Database 工厂方法 ==============

std::unique_ptr<Database> Database::create(const std::string& type) {
    Logger::instance().debug("Creating database of type: " + type);

    if (type == "sqlite" || type == "sqlite3") {
        return std::make_unique<SqliteDatabase>();
    }

    // 可以添加其他数据库类型支持
    // if (type == "mysql") { ... }
    // if (type == "postgres") { ... }

    Logger::instance().error("Unknown database type: " + type);
    return nullptr;
}

// ============== Transaction 实现 ==============

Transaction::Transaction(Database& db)
    : db_(db)
    , committed_(false)
    , rolled_back_(false) {

    auto result = db_.beginTransaction();
    if (result.isError()) {
        Logger::instance().error("Failed to begin transaction: " +
                                result.message);
    }
}

Transaction::~Transaction() {
    if (!committed_ && !rolled_back_) {
        // 未显式提交或回滚，自动回滚
        Logger::instance().warning("Transaction not committed, rolling back");
        rollback();
    }
}

void Transaction::commit() {
    if (committed_ || rolled_back_) {
        return;
    }

    auto result = db_.commit();
    if (result.isSuccess()) {
        committed_ = true;
        Logger::instance().debug("Transaction committed");
    } else {
        Logger::instance().error("Failed to commit: " + result.message);
    }
}

void Transaction::rollback() {
    if (committed_ || rolled_back_) {
        return;
    }

    auto result = db_.rollback();
    if (result.isSuccess()) {
        rolled_back_ = true;
        Logger::instance().debug("Transaction rolled back");
    } else {
        Logger::instance().error("Failed to rollback: " + result.message);
    }
}

}  // namespace storage
}  // namespace mylib
