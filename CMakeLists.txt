cmake_minimum_required(VERSION 3.10)
project(KeyValueStoreServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find threads
find_package(Threads REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/KeyValueStore.cpp
    src/Command.cpp
    src/CommandParser.cpp
    src/State.cpp
    src/ClientSession.cpp
    src/Server.cpp
)

# Header files (for IDE visibility)
set(HEADERS
    include/KeyValueStore.h
    include/Command.h
    include/CommandParser.h
    include/State.h
    include/ClientSession.h
    include/TransactionContext.h
    include/Server.h
)

# Create executable
add_executable(target_exec ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(target_exec PUBLIC include)

# Link libraries
target_link_libraries(target_exec Threads::Threads)

if(WIN32)
    target_link_libraries(target_exec ws2_32)
endif()
