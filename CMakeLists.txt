cmake_minimum_required(VERSION 3.14)

project(mini_db)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

enable_testing()

add_subdirectory(googletest)

set(Sources
    buffer/buffer.cpp
    buffer/buffer_manager.cpp
    file/block_id.cpp
    file/file_manager.cpp
    file/page.cpp
    log/log_manager.cpp
    log/log_record.cpp
    log/log_iterator.cpp
    log/commit_record.cpp
    log/rollback_record.cpp
    log/set_int_record.cpp
    log/set_string_record.cpp
    log/start_record.cpp
    transaction/transaction.cpp
    transaction/buffer_list.cpp
    transaction/recovery/recovery_manager.cpp
)

set(Headers
    buffer/buffer.h
    buffer/buffer_manager.h
    file/block_id.h
    file/file_manager.h
    file/page.h
    log/log_manager.h
    log/log_iterator.h
    log/log_record.h
    log/commit_record.h
    log/rollback_record.h
    log/set_int_record.h
    log/set_string_record.h
    log/start_record.h
    log/checkpoint_record.h
    transaction/transaction.h
    transaction/buffer_list.h
    transaction/recovery/recovery_manager.h
)

add_library(${PROJECT_NAME} STATIC ${Sources} ${Headers})

add_subdirectory(test)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(mini_db_app main.cpp)

target_link_libraries(mini_db_app PRIVATE mini_db)