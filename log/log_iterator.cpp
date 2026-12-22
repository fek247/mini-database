#include "log_iterator.h"

namespace MiniDB {
    bool LogIterator::hasNext() {
        return _curr_offset < _file_manager.blockSize() || _block_id.blockNumber() > 0;
    }

    std::optional<std::vector<std::byte>> LogIterator::next() {
        if (!hasNext()) {
            return std::nullopt;
        }

        if (_curr_offset == _file_manager.blockSize()) {
            _block_id = BlockId(_block_id.fileName(), _block_id.blockNumber() - 1);
            moveToBlock(_block_id);
        }
        std::vector<std::byte> bytes = _log_iterator_page.getBytes(_curr_offset);
        _curr_offset += sizeof(int) + bytes.size();

        return bytes;
    }

    void LogIterator::moveToBlock(const BlockId& block) {
        _file_manager.read(block, _log_iterator_page);
        _boundary = _log_iterator_page.getInt(0);
        _curr_offset = _boundary;
    }
}