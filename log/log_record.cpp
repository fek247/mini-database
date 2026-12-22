#include "log_record.h"
#include "checkpoint_record.h"
#include "start_record.h"
#include "commit_record.h"
#include "rollback_record.h"
#include "set_int_record.h"
#include "set_string_record.h"
#include "transaction/transaction.h"

namespace MiniDB {
    std::unique_ptr<LogRecord> LogRecord::createLogRecord(std::vector<std::byte>& bytes) {
        Page p(bytes);
        int type = p.getInt(0);
        switch (type) {
            case CHECKPOINT: 
                return std::make_unique<CheckPointRecord>();
            case START:
                return std::make_unique<StartRecord>(p);
            case COMMIT:
                return std::make_unique<CommitRecord>(p);
            case ROLLBACK:
                return std::make_unique<RollbackRecord>(p);
            case SETINT:
                return std::make_unique<SetIntRecord>(p);
            case SETSTRING:
                return std::make_unique<SetStringRecord>(p);
            default:
                throw std::runtime_error("Unsupport " + std::to_string(type));
        }
    };
}