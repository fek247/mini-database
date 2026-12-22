#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <stdexcept>
#include "file/page.h"

namespace MiniDB {
    class Transaction;

    class LogRecord {
        public:
            virtual ~LogRecord() = default;
            enum Type : int32_t {
                CHECKPOINT = 0, START, COMMIT, ROLLBACK, SETINT, SETSTRING
            };
            virtual int op() = 0;
            virtual int txNumber() = 0;
            virtual void undo(Transaction& tx) = 0;
            static std::unique_ptr<LogRecord> createLogRecord(std::vector<std::byte>& bytes);
    };
}