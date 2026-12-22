#pragma once
#include "log_record.h"
#include "file/page.h"
#include "log/log_manager.h"

namespace MiniDB {
    class Transaction;

    class StartRecord : public LogRecord {
        public:
            StartRecord(Page& page);
            int op() { return LogRecord::START; };
            int txNumber() { return _tx_number; };
            void undo(Transaction& tx) {};
            static int writeToLog(LogManager& log_mgr, int tx_num);
        private:
            int _tx_number;
    };
}