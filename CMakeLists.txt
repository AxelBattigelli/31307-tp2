cmake_minimum_required(VERSION 3.16)

project(domaine
    VERSION 1.0
    LANGUAGES CXX
    DESCRIPTION "Domaine des Deux Ceps, examen INF31307"
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src)

find_package(Doxygen)
if(DOXYGEN_FOUND)
    add_custom_target(doc
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Génération de la documentation Doxygen dans docs/html"
        VERBATIM
    )
endif()
