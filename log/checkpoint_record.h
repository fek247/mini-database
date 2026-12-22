#pragma once

#include "log/log_manager.h"
#include "log_record.h"

namespace MiniDB {
    class Transaction;

    class CheckPointRecord : public LogRecord {
        public:
            int op() { return LogRecord::CHECKPOINT; };
            int txNumber() { return -1; };
            void undo(Transaction& tx) {};
            static int writeToLog(LogManager& log_mgr, int tx_num) {
                return log_mgr.append(std::vector<std::byte>{LogRecord::CHECKPOINT});
            }
        private:
    };
}