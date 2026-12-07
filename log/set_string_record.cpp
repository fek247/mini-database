#include "set_string_record.h"

namespace MiniDB {
    SetStringRecord::SetStringRecord(Page& page) {
        _tx_number = page.getInt(4);
        std::string file_name = page.getString(4 + sizeof(_tx_number));
        int block_number_pos = 4 + sizeof(_tx_number) + page.maxLength(file_name.length());
        _block_id = BlockId(file_name, page.getInt(block_number_pos));
        int offset_pos = 4 + block_number_pos;
        _offset = page.getInt(offset_pos);
        int val_offset = sizeof(int) + offset_pos;
        _val = page.getString(val_offset);
    };

    void SetStringRecord::undo(Transaction& tx) {
        tx.pin(_block_id);
        tx.setString(_block_id, _offset, _val, false);
        tx.unpin(_block_id);
    }

    int SetStringRecord::writeToLog(LogManager& log_mgr, int tx_num, BlockId& block_id, int offset, std::string str) {
        int tx_num_pos = 4;
        int block_file_pos = tx_num_pos + sizeof(tx_num_pos);
        int block_number_pos = block_file_pos + Page::maxLength(block_id.fileName().length());
        int offset_pos = block_number_pos + sizeof(block_number_pos);
        int val_pos = offset_pos + sizeof(offset_pos);
        int record_len = val_pos + str.length();

        Page page(record_len);
        page.setInt(0, LogRecord::SETSTRING);
        page.setInt(tx_num_pos, tx_num);
        page.setString(block_file_pos, block_id.fileName());
        page.setInt(block_number_pos, block_id.blockNumber());
        page.setInt(offset_pos, offset);
        page.setString(val_pos, str);

        return log_mgr.append(page.contents());
    }
}