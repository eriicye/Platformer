cmake_minimum_required(VERSION 3.28)

# Zancle's own CMake sets policy CMP0168, so use CMake 3.30 or newer in practice.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

project(Platformer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Zancle (Vittorio Romeo's SFML fork) -- fetched at configure time.
# Pinned to a commit because the library is experimental and its API moves.
# Only the graphics stack is needed (this game has no sound or networking).
# NOTE: the first configure downloads Zancle and its dependencies (SDL3, FreeType, ...).
# ---------------------------------------------------------------------------
set(ZA_BUILD_AUDIO   OFF CACHE BOOL "" FORCE)
set(ZA_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(ZA_BUILD_IMGUI   OFF CACHE BOOL "" FORCE)

if(EMSCRIPTEN)
    # Zancle passes link-only flags (--shell-file) to compile steps; silence the resulting warning flood.
    add_compile_options(-Wno-unused-command-line-argument)
endif()

include(FetchContent)
FetchContent_Declare(
    Zancle
    GIT_REPOSITORY https://github.com/vittorioromeo/zancle.git
    GIT_TAG        6c410fd608cad92fc34b673a65d23eb3003d9ff3
)
FetchContent_MakeAvailable(Zancle)

if(EMSCRIPTEN)
    # Zancle's Emscripten flags point at ${CMAKE_SOURCE_DIR}/emscripten/{shell.html,pre.js}, which is *its* source
    # directory when built standalone but *ours* when fetched like this. Copy the files to where it looks
    # (the copy is git-ignored).
    file(COPY ${zancle_SOURCE_DIR}/emscripten DESTINATION ${CMAKE_SOURCE_DIR})
endif()

# ---------------------------------------------------------------------------
# Game
# ---------------------------------------------------------------------------
add_executable(Platformer
    src/main.cpp src/Constants.h src/Assets.h
    src/Window.h src/Window.cpp
    src/Player.h src/Player.cpp
    src/Map.h src/Map.cpp
    src/Portal.h src/Portal.cpp
    src/Enemy.h src/Enemy.cpp
    src/Lava.h src/Lava.cpp
    src/MovingPlatforms.h src/MovingPlatforms.cpp)

target_link_libraries(Platformer PRIVATE Zancle::Graphics)

if(EMSCRIPTEN)
    # Zancle's Emscripten flags live in a variable scoped to Zancle's own
    # directory, so they are repeated here (mirrors zancle/cmake/Config.cmake).
    target_compile_options(Platformer PRIVATE
        -pthread
        $<$<CONFIG:Release>:-O3>
        $<$<CONFIG:Release>:-flto>)

    target_link_options(Platformer PRIVATE
        $<$<CONFIG:Release>:-O3>
        $<$<CONFIG:Release>:-flto>
        -pthread
        -sUSE_PTHREADS=1
        -sPTHREAD_POOL_SIZE_STRICT=0
        -sASYNCIFY=1                      # lets the plain `while (true)` game loop yield to the browser
        -sASYNCIFY_IGNORE_INDIRECT=1
        -sALLOW_MEMORY_GROWTH=1
        -sTOTAL_MEMORY=128mb
        -sSTACK_SIZE=4mb
        -sMIN_WEBGL_VERSION=2
        -sMAX_WEBGL_VERSION=2
        -sGL_EXPLICIT_UNIFORM_LOCATION=1
        -sFORCE_FILESYSTEM=1
        -sEXIT_RUNTIME=1
        -sFETCH=1
        # Zancle's JS glue reads Module["HEAPU32"] etc.; without exporting them it throws at startup
        -sEXPORTED_RUNTIME_METHODS=HEAPU32,HEAP8,getValue,setValue,requestFullscreen
        --emrun
        "SHELL:--pre-js ${zancle_SOURCE_DIR}/emscripten/pre.js"
        "SHELL:--shell-file ${CMAKE_SOURCE_DIR}/web/shell.html"   # our own page (no Zancle header/links)
        "SHELL:--embed-file ${CMAKE_SOURCE_DIR}/res@res")   # game loads "res/..." from the virtual filesystem

    set_target_properties(Platformer PROPERTIES SUFFIX ".html")

    # The shell page loads this service worker (it adds the cross-origin-isolation headers that threaded
    # WebAssembly needs, which static hosts like GitHub Pages cannot set). It must sit next to the .html file.
    add_custom_command(TARGET Platformer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
                ${zancle_SOURCE_DIR}/emscripten/coi-serviceworker.js $<TARGET_FILE_DIR:Platformer>/coi-serviceworker.js)
else()
    # Desktop: put the assets next to the executable so "res/..." resolves when it is run from its own folder.
    add_custom_command(TARGET Platformer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                ${CMAKE_SOURCE_DIR}/res $<TARGET_FILE_DIR:Platformer>/res)
endif()
