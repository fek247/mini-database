#pragma once
#include "log_record.h"

namespace MiniDB {
    class RollbackRecord : public LogRecord {
        public:
            int op() { return LogRecord::ROLLBACK; };
            int txNumber() { return _tx_number; };
            void undo(int tx_num) {};
        private:
            int _tx_number;
    };
}