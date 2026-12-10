#pragma once
#include "buffer/buffer.h"
#include "buffer/buffer_manager.h"
#include "log/commit_record.h"
#include "log/log_manager.h"
#include "transaction/transaction.h"

namespace MiniDB {
    class RecoveryManager {
        public:
            RecoveryManager(BufferManager& buffer_mgr, LogManager& log_mgr, Transaction& tx) : _buffer_mgr(buffer_mgr), _log_mgr(log_mgr), _tx(tx) {};
            void commit();
            void rollback();
            void recover();
            int setInt(Buffer& buff, int offset, int val);
            int setString(Buffer& buff, int offset, std::string& str);
        private:
            BufferManager& _buffer_mgr;
            LogManager& _log_mgr;
            Transaction& _tx;
            int _tx_num = -1;
    };
}