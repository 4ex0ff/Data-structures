cmake_minimum_required(VERSION 3.30)

option(BUILD_GMOCK "Builds the googlemock subproject" OFF)

project(DataStructures LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(CTest)
enable_testing()

if(BUILD_TESTING)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/gtest/googletest-1.18.0")
endif()

# Вспомогательная функция для регистрации структуры данных
# Использование: add_structure(NAME <name> [DEPENDS <target1> <target2> ...])
function(add_structure)
    cmake_parse_arguments(ARG "" "NAME" "DEPENDS" ${ARGN})

    set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
    set(TEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/test")

    add_library(${ARG_NAME} INTERFACE)
    target_include_directories(${ARG_NAME} INTERFACE "${INCLUDE_DIR}")

    if(ARG_DEPENDS)
        target_link_libraries(${ARG_NAME} INTERFACE ${ARG_DEPENDS})
    endif()

    # Чтобы заголовки отображались в дереве проекта IDE
    file(GLOB_RECURSE HDRS CONFIGURE_DEPENDS "${INCLUDE_DIR}/*.h*")
    target_sources(${ARG_NAME} INTERFACE ${HDRS})

    if(BUILD_TESTING AND EXISTS "${TEST_DIR}")
        file(GLOB_RECURSE TEST_SRCS CONFIGURE_DEPENDS "${TEST_DIR}/*.c*")
        file(GLOB_RECURSE TEST_HDRS CONFIGURE_DEPENDS "${TEST_DIR}/*.h*")

        if(TEST_SRCS)
            set(TEST_TARGET "test_${ARG_NAME}")
            add_executable(${TEST_TARGET} ${TEST_SRCS} ${TEST_HDRS})
            set_target_properties(${TEST_TARGET} PROPERTIES FOLDER "${ARG_NAME}")

            target_link_libraries(${TEST_TARGET} PRIVATE
                ${ARG_NAME}
                gtest
                gtest_main
            )

            add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
        endif()
    endif()
endfunction()

add_subdirectory(vector)
add_subdirectory(stack)
add_subdirectory(queue)
add_subdirectory(tasks)