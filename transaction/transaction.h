#pragma once

#include <atomic>
#include "file/file_manager.h"
#include "log/log_manager.h"
#include "buffer/buffer_manager.h"
#include "file/block_id.h"
#include "buffer_list.h"
#include "transaction/recovery/recovery_manager.h"

namespace MiniDB {
    class Transaction {
        public:
            Transaction(FileManager& file_mgr, LogManager& log_mgr, BufferManager& buffer_mgr) 
                : _file_mgr(file_mgr),
                _log_mgr(log_mgr), 
                _buffer_mgr(buffer_mgr), 
                _buffer_list(buffer_mgr),
                _id(nextTxNum()), 
                _recovery_mgr(RecoveryManager(buffer_mgr, *this, _id, log_mgr)) {};
            void commit();
            void rollback();
            void recover();
            void pin(BlockId& block);
            void unpin(BlockId& block);
            int getInt(BlockId& block, int offset);
            std::string getString(BlockId& block, int offset);
            void setInt(BlockId& block, int offset, int val, bool okToLog);
            void setString(BlockId& block, int offset, std::string val, bool okToLog);
            int avaliableBuffs();
            int size(const std::string& file_name);
            BlockId append(const std::string& file_name);
            int blockSize() { return _file_mgr.blockSize(); };
        private:
            FileManager& _file_mgr;
            LogManager& _log_mgr;
            BufferManager& _buffer_mgr;
            unsigned int _id;
            BufferList _buffer_list;
            RecoveryManager _recovery_mgr;
            static inline std::atomic<int> _next_tx_num = 0;
            int nextTxNum();
    };
};