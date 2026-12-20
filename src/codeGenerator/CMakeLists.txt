cmake_minimum_required(VERSION 3.14)
project(CodeGenerator LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()

include(FetchContent)

if(NOT TARGET nlohmann_json::nlohmann_json)
    FetchContent_Declare(
        json
        GIT_REPOSITORY "https://github.com/nlohmann/json"
        GIT_TAG v3.11.3
    )
    set(JSON_BuildTests OFF CACHE INTERNAL "")
    FetchContent_MakeAvailable(json)
endif()

set(LEXER_DIR  ${CMAKE_CURRENT_SOURCE_DIR}/../lexer)
set(PARSER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../parser)

add_executable(codegen
    main_codegen.cpp
    CodeGen.cpp
)

target_include_directories(codegen PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/headers
    ${PARSER_DIR}
    ${PARSER_DIR}/headers
    ${LEXER_DIR}
    ${LEXER_DIR}/headers
)

target_link_libraries(codegen PRIVATE
    nlohmann_json::nlohmann_json
)