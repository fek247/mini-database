#pragma once
#include <string>
#include "log_record.h"

namespace MiniDB {
    class SetStringRecord : public LogRecord {
        public:
            int op() { return LogRecord::SETSTRING; };
            int txNumber() { return _tx_number; };
            void undo(int tx_num) {};
        private:
            int _tx_number;
            std::string _file_name;
            int _block_number;
            int _offset;
            std::string _old_val;
            std::string _new_val;
    };
}