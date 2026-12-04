#pragma once

#include "file/page.h"
#include "log/log_manager.h"
#include "log_record.h"

namespace MiniDB {
    class RollbackRecord : public LogRecord {
        public:
            RollbackRecord(Page& page);
            int op() { return LogRecord::ROLLBACK; };
            int txNumber() { return _tx_number; };
            void undo(int tx_num) {};
            static int writeToLog(LogManager& log_mgr, int tx_num);
        private:
            int _tx_number;
    };
}