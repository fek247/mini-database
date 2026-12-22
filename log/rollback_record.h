#pragma once

#include "file/page.h"
#include "log/log_manager.h"
#include "log_record.h"

namespace MiniDB {
    class Transaction;
    
    class RollbackRecord : public LogRecord {
        public:
            RollbackRecord(Page& page);
            int op() { return LogRecord::ROLLBACK; };
            int txNumber() { return _tx_number; };
            void undo(Transaction& tx) {};
            static int writeToLog(LogManager& log_mgr, int tx_num);
        private:
            int _tx_number;
    };
}