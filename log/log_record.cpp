#include "log_record.h"
#include "checkpoint_record.h"
#include "start_record.h"
#include "commit_record.h"
#include "rollback_record.h"
#include "set_int_record.h"
#include "set_string_record.h"
#include "transaction/transaction.h"

namespace MiniDB {
    LogRecord LogRecord::createLogRecord(std::vector<std::byte>& bytes) {
        Page p(bytes);
        int type = p.getInt(0);
        switch (type) {
            case CHECKPOINT: 
                return CheckPointRecord();
            case START:
                return StartRecord(p);
            case COMMIT:
                return CommitRecord(p);
            case ROLLBACK:
                return RollbackRecord(p);
            case SETINT:
                return SetIntRecord(p);
            case SETSTRING:
                return SetStringRecord(p);
            default:
                throw std::runtime_error("Unsupport " + type);
        }
    };
}