add_executable(logger_app src/main.cpp)

target_link_libraries(logger_app PRIVATE Logger::logger Threads::Threads)
