#pragma once

#include <optional>
#include "file/file_manager.h"
#include "file/block_id.h"
#include "file/page.h"

namespace MiniDB {
    class LogIterator {
        public:
            LogIterator(FileManager& file_manager, const BlockId& block_id) :  _file_manager(file_manager), _block_id(block_id), _log_iterator_page(file_manager.blockSize()) {
                moveToBlock(block_id);
            };
            bool hasNext();
            std::optional<std::vector<std::byte>> next();
        private:
            FileManager& _file_manager;
            BlockId _block_id;
            Page _log_iterator_page;
            int _boundary;
            int _curr_offset;
            void moveToBlock(const BlockId& block);
    };
}