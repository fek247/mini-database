#pragma once

#include <string>

namespace MiniDB {
    class BlockId {
        public:
            BlockId() {};
            BlockId(const std::string& file_name, int block_number)
                : _file_name(file_name), _block_number(block_number) {};
            std::string fileName() const { return _file_name; }
            int blockNumber() const { return _block_number; }
            bool equals(const BlockId& block);
            std::string toString();
            int hashCode();
            bool operator==(const BlockId& other) const {
                return _block_number == other._block_number && _file_name == other._file_name;
            };

        private:
            std::string _file_name;
            int _block_number;
        };
}

namespace std {
    template<>
    struct hash<MiniDB::BlockId> {
        std::size_t operator()(const MiniDB::BlockId& block) const noexcept {
            std::size_t h1 = std::hash<std::string>{}(block.fileName());
            std::size_t h2 = std::hash<int>{}(block.blockNumber());
            return h1 ^ (h2 << 1);
        }
    };
}