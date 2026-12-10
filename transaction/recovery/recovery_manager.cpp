#include "recovery_manager.h"

namespace MiniDB {
    void RecoveryManager::commit() {
        _buffer_mgr.flushAll(_tx_num);
        int lsn = CommitRecord::writeToLog(_log_mgr, _tx_num);
        _log_mgr.flush(lsn);
    }

    void RecoveryManager::rollback() {
        
    }
}