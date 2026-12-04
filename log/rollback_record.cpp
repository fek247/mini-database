#include "rollback_record.h"

namespace MiniDB {
    RollbackRecord::RollbackRecord(Page& page) {
        _tx_number = page.getInt(4);
    }

    int RollbackRecord::writeToLog(LogManager& log_mgr, int tx_num) {
        Page page(8);
        page.setInt(0, LogRecord::ROLLBACK);
        page.setInt(4, tx_num);

        return log_mgr.append(page.contents());
    }
}