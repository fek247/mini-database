#pragma once

#include <string>
#include <vector>
#include <cstring>

namespace MiniDB {
    class Page {
        public:
            static constexpr int BYTES_PER_CHAR = 1;

            Page(int block_size) : _byte_buffers(block_size) {};
            Page(std::vector<std::byte>& bytes);
            void setInt(int offset, int val);
            void setBytes(int offset, const std::vector<std::byte>& val);
            void setString(int offset, const std::string& str);
            int getInt(int offset);
            std::string getString(int offset);
            std::vector<std::byte> getBytes(int offset);
            // Get the number of bytes needed to store a string of length strlen
            static int maxLength(int strlen);
            std::byte* data() { return _byte_buffers.data(); };
            std::vector<std::byte>& contents() { return _byte_buffers; };
            void clear();
        private:
            std::vector<std::byte> _byte_buffers;
    };
}