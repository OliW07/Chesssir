
cmake_minimum_required(VERSION 3.10)


project(ChessEngine CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O0 -gdwarf-4")
elseif(MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /Od /Zi")
    #fix msvc warnings
    add_compile_options(/W4)
endif()

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo) 
endif()

add_library(core 
src/board/attacks.cpp
src/board/board.cpp
src/board/moveGen.cpp
src/board/moveHandler.cpp

src/core/zobrist.cpp

src/search/engine.cpp
src/search/transpositionTable.cpp

src/io/log.cpp
src/io/uci.cpp

src/notation/fen.cpp

tools/perft.cpp
)

target_compile_definitions(core PUBLIC 
    PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(core 
    PUBLIC src tools tests
)

add_executable(
    chess_engine 
    src/core/main.cpp
)

target_link_libraries(chess_engine PRIVATE core)
    include(FetchContent)
    FetchContent_Declare(
      googletest
      URL https://github.com/google/googletest/archive/refs/heads/main.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(
        unit_tests 
        tests/perftTest.cpp
        tests/searchTest.cpp
        tests/drawTest.cpp
        tests/zobristTest.cpp
        tests/TTTest.cpp
        tests/evalTest.cpp
        tests/moveOrderTest.cpp
        
    )
    target_link_libraries(unit_tests PRIVATE core gtest_main)


    include(GoogleTest)
    gtest_discover_tests(unit_tests)
  
