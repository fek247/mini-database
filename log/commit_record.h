#pragma once
#include "log_record.h"

namespace MiniDB {
    class CommitRecord : public LogRecord {
        public:
            int op() { return LogRecord::COMMIT; };
            int txNumber() { return _tx_number; };
            void undo(int tx_num) {};
        private:
            int _tx_number;
    };
}