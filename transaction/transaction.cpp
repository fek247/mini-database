#include "transaction.h"

namespace MiniDB {
    void Transaction::commit() {
        _recovery_mgr.commit();
    }

    void Transaction::rollback() {

    }

    void Transaction::recover() {

    }

    void Transaction::pin(BlockId& block) {
        _buffer_list.pin(block);
    }

    void Transaction::unpin(BlockId& block) {
        _buffer_list.unpin(block);
    }

    int Transaction::getInt(BlockId& block, int offset) {
        return 0;
    }

    std::string Transaction::getString(BlockId& block, int offset) {
        return std::string("");
    }

    void Transaction::setInt(BlockId& block, int offset, int val, bool okToLog) {

    }

    void Transaction::setString(BlockId& block, int offset, std::string val, bool okToLog) {

    }

    int Transaction::avaliableBuffs() {
        return 0;
    }

    int Transaction::size(const std::string& file_name) {
        return 0;
    }

    BlockId Transaction::append(const std::string& file_name) {
        return _file_mgr.append(file_name);
    }

    int Transaction::nextTxNum() {
        _next_tx_num++;
    }
}