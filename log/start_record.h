#pragma once
#include "log_record.h"

namespace MiniDB {
    class StartRecord : public LogRecord {
        public:
            int op() { return LogRecord::START; };
            int txNumber() { return _tx_number; };
            void undo(int tx_num) {};
        private:
            int _tx_number;
    };
}