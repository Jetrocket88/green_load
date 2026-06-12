cmake_minimum_required(VERSION 3.31)
project(green_load VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(GREEN_LOAD_BUILD_TESTS "Build tests" ${PROJECT_IS_TOP_LEVEL})
option(GREEN_LOAD_BUILD_EXAMPLES "Build examples" ${PROJECT_IS_TOP_LEVEL})

file(GLOB_RECURSE GREEN_LOAD_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_library(green_load ${GREEN_LOAD_SOURCES})
add_library(green_load::green_load ALIAS green_load)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(green_load PUBLIC cxx_std_20)

if (GREEN_LOAD_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if (GREEN_LOAD_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(TARGETS green_load
    EXPORT green_loadTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT green_loadTargets
    FILE green_loadTargets.cmake
    NAMESPACE green_load::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/green_load
)

configure_package_config_file(
    cmake/green_loadConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/green_loadConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/green_load
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/green_loadConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/green_loadConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/green_loadConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/green_load
)

target_compile_definitions(green_load_tests PRIVATE
    FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)

