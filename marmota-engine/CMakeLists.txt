project(marmota-engine LANGUAGES C)

cmake_minimum_required(VERSION 3.16)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_C_FLAGS_RELEASE "-O2")
set(CMAKE_C_COMPILER clang)

find_package(SQLite3 REQUIRED)
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

add_library(marmota-engine STATIC
        src/marmota_assets_db.c
        src/marmota_assets_db_writer.c
        src/marmota_engine.c
)

target_include_directories(marmota-engine
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(marmota-engine
        PUBLIC
        SQLite::SQLite3
        SDL2::SDL2
        SDL2_image::SDL2_image
)

