add_executable(test_log_level test_log_level.cpp)
target_link_libraries(test_log_level PRIVATE Logger::static)
target_include_directories(test_log_level PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(test_log_message test_log_message.cpp)
target_link_libraries(test_log_message PRIVATE Logger::static)
target_include_directories(test_log_message PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(test_logger test_logger.cpp)
target_link_libraries(test_logger PRIVATE Logger::static)
target_include_directories(test_logger PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(test_queue test_queue.cpp)
target_link_libraries(test_queue PRIVATE Threads::Threads)
target_include_directories(test_queue PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/app/src
)

add_executable(test_statistics
    test_statistics.cpp
    ${CMAKE_SOURCE_DIR}/stats/src/Statistics.cpp
)
target_link_libraries(test_statistics PRIVATE Logger::static)
target_include_directories(test_statistics PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/stats/src
)

add_test(NAME log_level COMMAND test_log_level)
add_test(NAME log_message COMMAND test_log_message)
add_test(NAME logger COMMAND test_logger)
add_test(NAME queue COMMAND test_queue)
add_test(NAME statistics COMMAND test_statistics)
