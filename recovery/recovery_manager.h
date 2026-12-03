#pragma once
#include "buffer/buffer.h"

namespace MiniDB {
    class RecoveryManager {
        public:
            void commit();
            void rollback();
            void recover();
            int setInt(Buffer& buff, int offset, int val);
            int setString(Buffer& buff, int offset, std::string& str);
        private:

    };
}