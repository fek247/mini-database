#include "commit_record.h"

namespace MiniDB {
    CommitRecord::CommitRecord(Page& page) {
        _tx_number = page.getInt(4);
    }

    int CommitRecord::writeToLog(LogManager& log_mgr, int tx_num) {
        Page page(8);
        page.setInt(0, LogRecord::COMMIT);
        page.setInt(4, tx_num);

        return log_mgr.append(page.contents());
    }
}