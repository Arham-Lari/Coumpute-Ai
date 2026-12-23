
cmake_minimum_required(VERSION 3.20)

project(ComputeAI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Drogon CONFIG REQUIRED)

# Find MongoDB drivers
find_package(bsoncxx CONFIG REQUIRED)
find_package(mongocxx CONFIG REQUIRED)

add_executable(educompute
    main.cpp
    controllers/HealthController.cpp
    controllers/NodeController.cpp
    services/NodeService.cpp
)

target_link_libraries(educompute
    PRIVATE 
    Drogon::Drogon
    mongo::mongocxx_shared
    mongo::bsoncxx_shared
)

