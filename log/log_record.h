#pragma once

namespace MiniDB {
    class LogRecord {
        public:
            static const int CHECKPOINT = 0, START = 1, COMMIT = 2, ROLLBACK = 3, SETINT = 4, SETSTRING = 5; 
            virtual int op();
            virtual int txNumber();
            virtual void undo(int tx_num);
    };
}