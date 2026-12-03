#pragma once
#include <string>
#include "log_record.h"

namespace MiniDB {
    class SetIntRecord : public LogRecord {
        public:
            int op() { return LogRecord::SETINT; };
            int txNumber() { return _tx_number; };
            void undo(int tx_num) {};
        private:
            int _tx_number;
            std::string _file_name;
            int _block_number;
            int _offset;
            int _old_val;
            int _new_val;
    };
}