cmake_minimum_required(VERSION 3.20)

project(marmota-assets-builder LANGUAGES CXX)

set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(../marmota-engine marmota-engine-build)

find_package(Threads REQUIRED)
find_package(ftxui CONFIG REQUIRED)
find_package(cxxopts REQUIRED)
find_package(nlohmann_json REQUIRED)

include_directories(include)
include_directories(include/tui)
include_directories(include/builder)
include_directories(include/model)
include_directories(../engine/include)

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/MarmotaAssetsBuilder.cpp
        src/tui/AssetsBrowser.cpp
        src/tui/StatesBrowser.cpp
        src/tui/InfoDisplayer.cpp
        src/builder/BuilderTask.cpp
        src/builder/SpriteSheet.cpp
        src/model/AssetsModel.cpp
        src/tui/MarmotaComponent.cpp
        src/builder/SpriteSheetMetadata.cpp
        src/builder/SpriteSheetImg.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Threads::Threads
        ftxui::ftxui
        ${cxxopts_LIBRARIES}
        marmota-engine
        nlohmann_json::nlohmann_json
)