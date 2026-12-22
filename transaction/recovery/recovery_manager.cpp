#include "recovery_manager.h"

namespace MiniDB {
    void RecoveryManager::commit() {
        _buffer_mgr.flushAll(_tx_num);
        int lsn = CommitRecord::writeToLog(_log_mgr, _tx_num);
        _log_mgr.flush(lsn);
    }

    void RecoveryManager::rollback() {
        doRollback();
        // _buffer_mgr.flushAll(_tx_num);

    }

    void RecoveryManager::doRollback() {
        LogIterator iter = _log_mgr.iterator();
        while (iter.hasNext()) {
            auto bytes = iter.next().value();
            auto rec = LogRecord::createLogRecord(bytes).get();
            if (rec->txNumber() == _tx_num) {
                if (rec->op() == LogRecord::START) {
                    break;
                }
                rec->undo(_tx);
            }
        }
    }
}