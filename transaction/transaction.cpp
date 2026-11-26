#include "transaction.h"

namespace MiniDB {
    void Transaction::commit() {

    }

    void Transaction::rollback() {

    }

    void Transaction::recover() {

    }

    BlockId Transaction::append(const std::string& file_name) {
        return _file_mgr.append(file_name);
    }
}