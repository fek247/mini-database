#include "start_record.h"

namespace MiniDB {
    StartRecord::StartRecord(Page& page) {
        _tx_number = page.getInt(4);
    }

    int StartRecord::writeToLog(LogManager& log_mgr, int tx_num) {
        Page page(8);
        page.setInt(0, LogRecord::START);
        page.setInt(4, tx_num);

        return log_mgr.append(page.contents());
    }
}