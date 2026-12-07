#pragma once

#include "file/block_id.h"
#include "file/page.h"
#include "log_record.h"
#include "log/log_manager.h"
#include "transaction/transaction.h"

namespace MiniDB {
    class SetStringRecord : public LogRecord {
        public:
            SetStringRecord(Page& page);
            int op() { return LogRecord::SETSTRING; };
            int txNumber() { return _tx_number; };
            void undo(Transaction& tx) override;
            static int writeToLog(LogManager& log_mgr, int tx_num, BlockId& block_id, int offset, std::string str);
        private:
            int _tx_number;
            int _offset;
            BlockId _block_id;
            std::string _val;
    };
}