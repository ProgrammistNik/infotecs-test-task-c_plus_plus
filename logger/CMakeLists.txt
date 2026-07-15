set(LOGGER_SOURCES
    src/LogLevel.cpp
    src/LogMessage.cpp
    src/FileSink.cpp
    src/SocketSink.cpp
    src/Logger.cpp
)

add_library(logger_static STATIC ${LOGGER_SOURCES})
add_library(logger_shared SHARED ${LOGGER_SOURCES})

foreach(logger_target logger_static logger_shared)
    target_include_directories(${logger_target} PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    )
    set_target_properties(${logger_target} PROPERTIES OUTPUT_NAME logger)
endforeach()

set_target_properties(logger_shared PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    VERSION 1.0.0
    SOVERSION 1
)

add_library(Logger::static ALIAS logger_static)
add_library(Logger::shared ALIAS logger_shared)

option(LOGGER_LINK_SHARED "Link applications against the shared logger library" OFF)
if(LOGGER_LINK_SHARED)
    add_library(Logger::logger ALIAS logger_shared)
else()
    add_library(Logger::logger ALIAS logger_static)
endif()
