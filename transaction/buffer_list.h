#pragma once

#include <algorithm>
#include <vector>
#include <unordered_map>
#include "file/block_id.h"
#include "buffer/buffer.h"
#include "buffer/buffer_manager.h"

namespace MiniDB {
    class BufferList {
        public:
            BufferList(BufferManager& buff_mgr) : _buff_mgr(buff_mgr) {};
            void pin(BlockId& block);
            void unpin(BlockId& block);
        private:
            std::unordered_map<BlockId, Buffer*> _buffer_map;
            std::vector<Buffer*> _pin_buffers;
            BufferManager& _buff_mgr;
    };
}