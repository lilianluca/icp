cmake_minimum_required(VERSION 4.0) 

# Version 4.0+ is needed to set working directory
# Make sure to use forward slashes (/) in the path!

project(icp VERSION 2026.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glm           CONFIG REQUIRED)
find_package(GLEW                 REQUIRED)
find_package(glfw3         CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

if(WIN32)
    # OpenCV extracted to C:/OpenCV (see lab 01 instructions), other location: -DOpenCV_DIR=...
    find_package(OpenCV CONFIG REQUIRED PATHS "C:/OpenCV/build")
elseif(UNIX)
    find_package(OpenCV CONFIG REQUIRED)
endif()

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# target_* příkazy a vlastnosti cíle lze nastavit až PO add_executable(...)
target_compile_definitions(${PROJECT_NAME} PRIVATE GLM_ENABLE_EXPERIMENTAL)

# Varování překladače.
# /utf-8: zdrojové soubory jsou v UTF-8.
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /utf-8)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
    DEBUGGER_WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
)

message(STATUS "My awesome project is using CMAKE SOURCE DIR: ${CMAKE_SOURCE_DIR}")

target_link_libraries(${PROJECT_NAME} PRIVATE 
    GLEW::GLEW
    glfw
    glm::glm
    nlohmann_json::nlohmann_json
    ${OpenCV_LIBS}
    imgui::imgui
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE
    ${OpenCV_INCLUDE_DIRS}
)

# Prototypy nápadů na semestrální projekt
add_subdirectory(prototypes)

# Osobní výukové příklady (složka learn/ není v gitu, u ostatních se přeskočí)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/learn/CMakeLists.txt")
    add_subdirectory(learn)
endif()
