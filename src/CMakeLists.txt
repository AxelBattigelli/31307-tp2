add_executable(${PROJECT_NAME} main.cpp)

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /utf-8)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

add_subdirectory(Journal)
add_subdirectory(Texte)
add_subdirectory(Cepage)
add_subdirectory(ListeChainee)
add_subdirectory(ArbreBinaire)
add_subdirectory(Produits)
add_subdirectory(Application)

enable_testing()
add_test(NAME verifier COMMAND ${PROJECT_NAME} --verifier)

add_custom_target(verifier
    COMMAND ${PROJECT_NAME} --verifier
    DEPENDS ${PROJECT_NAME}
    COMMENT "Contrôles internes de l'arbre, de la liste et de l'héritage"
)
