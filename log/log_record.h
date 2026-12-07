#pragma once

#include <stdexcept>
#include "file/page.h"
#include "transaction/transaction.h"

namespace MiniDB {
    class LogRecord {
        public:
            enum Type : int32_t {
                CHECKPOINT = 0, START, COMMIT, ROLLBACK, SETINT, SETSTRING
            };
            virtual int op() = 0;
            virtual int txNumber() = 0;
            virtual void undo(Transaction& tx) = 0;
            static LogRecord createLogRecord(std::vector<std::byte>& bytes);
    };
}