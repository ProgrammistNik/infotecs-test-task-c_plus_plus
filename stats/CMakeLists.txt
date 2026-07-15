add_executable(logger_stats
    src/main.cpp
    src/Statistics.cpp
)

target_link_libraries(logger_stats PRIVATE Logger::logger)
