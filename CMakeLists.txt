cmake_minimum_required(VERSION 3.16)
project(ShadowEscape CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(ShadowEscape
    main.cpp
    Entity.cpp
    Platform.cpp
    Collectible.cpp
    Enemy.cpp
    Player.cpp
    Level.cpp
    Game.cpp
)

target_link_libraries(ShadowEscape PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

if(WIN32)
    add_custom_command(TARGET ShadowEscape POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ShadowEscape>
            $<TARGET_FILE_DIR:ShadowEscape>
        COMMAND_EXPAND_LISTS
    )
endif()