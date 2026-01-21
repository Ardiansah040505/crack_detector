cmake_minimum_required (VERSION 3.16 FATAL_ERROR)

project (cracks)

set(CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Geant4 REQUIRED ui_all vis_all)

include (${Geant4_USE_FILE})

include_directories (
    ${PROJECT_SOURCE_DIR}/include
)

file (GLOB sources
    ${PROJECT_SOURCE_DIR}/src/*.cc
)

add_executable(cracks
    main.cc

    
    ${sources}
)

target_link_libraries(cracks 
    ${Geant4_LIBRARIES}
)

file (GLOB MACRO_FILES ${PROJECT_SOURCE_DIR}/macros/*.mac)
file (COPY ${MACRO_FILES} DESTINATION ${PROJECT_BINARY_DIR})

message (STATUS "Geant4 Version : ${Geant4_VERSION}")
message (STATUS "Project Cracks Configured Successfully")