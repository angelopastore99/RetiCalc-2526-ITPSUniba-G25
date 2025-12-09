cmake_minimum_required(VERSION 3.15)
project(EsoneroRetiUDP C)

set(CMAKE_C_STANDARD 99)

# Librerie di Windows
if (WIN32)
    set(PLATFORM_LIBS ws2_32)
endif()

# Eseguibile server
add_executable(server server.c)
target_link_libraries(server PRIVATE ${PLATFORM_LIBS})

# Eseguibile client
add_executable(client client.c)
target_link_libraries(client PRIVATE ${PLATFORM_LIBS})