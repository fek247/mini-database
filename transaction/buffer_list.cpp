#include "buffer_list.h"

namespace MiniDB {
    void BufferList::pin(BlockId& block) {
        Buffer* buff = _buff_mgr.pin(block);
        if (buff != nullptr) {
            _buffer_map[block] = buff;
            _pin_buffers.push_back(buff);
        }
    }

    void BufferList::unpin(BlockId& block) {
        Buffer* buff = _buffer_map[block];
        if (buff != nullptr) {
            Buffer& buffRef = *buff;
            _buff_mgr.unpin(buffRef);
            _pin_buffers.erase(std::remove(_pin_buffers.begin(), _pin_buffers.end(), buff), _pin_buffers.end());
        }
        _buffer_map.erase(block);
    }
}