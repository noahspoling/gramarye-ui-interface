cmake_minimum_required(VERSION 3.27)
project(gramarye-ui-interface C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

option(BUILD_WEB "Build with Emscripten (WebAssembly)" OFF)

if(EMSCRIPTEN OR BUILD_WEB)
    set(PLATFORM Web CACHE STRING "" FORCE)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

option(BUILD_SHARED_LIBS "Build shared library" OFF)

file(GLOB SRC_FILES "src/*.c")

add_library(gramarye-ui-interface 
    ${SRC_FILES}
)

target_include_directories(gramarye-ui-interface PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

option(GRAMARYE_UI_INTERFACE_INSTALL "Install gramarye-ui-interface" OFF)

if(GRAMARYE_UI_INTERFACE_INSTALL)
    include(GNUInstallDirs)
    install(TARGETS gramarye-ui-interface
        EXPORT uiInterfaceTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    install(EXPORT uiInterfaceTargets
        FILE uiInterfaceTargets.cmake
        NAMESPACE gramarye-ui-interface::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ui-interface
    )
endif()

if(NOT TARGET gramarye-ui-interface::gramarye-ui-interface)
    add_library(gramarye-ui-interface::gramarye-ui-interface ALIAS gramarye-ui-interface)
endif()

