#pragma once

#include "file/block_id.h"
#include "file/page.h"
#include "log/log_manager.h"
#include "log_record.h"
#include "transaction/transaction.h"

namespace MiniDB {
    class SetIntRecord : public LogRecord {
        public:
            SetIntRecord(Page& page);
            int op() { return LogRecord::SETINT; };
            int txNumber() { return _tx_number; };
            void undo(Transaction& tx) override;
            static int writeToLog(LogManager& log_mgr, int tx_num, BlockId& block_id, int offset, int val);
        private:
            int _tx_number;
            int _offset;
            BlockId _block_id;
            int _val;
    };
}