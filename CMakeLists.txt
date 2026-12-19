    cmake_minimum_required(VERSION 3.21)
    project(mojprojekt LANGUAGES CXX)

    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

    include(FetchContent)

    set(SDL_GIT_TAG      release-3.4.22 CACHE STRING "Tag SDL3")
    set(SDLIMAGE_GIT_TAG release-3.4.0  CACHE STRING "Tag SDL3_image")
    set(IMGUI_GIT_TAG    v1.91.8        CACHE STRING "Tag Dear ImGui")
    set(GLM_GIT_TAG      1.0.3)

    # --- SDL3 ---
    set(SDL_STATIC       ON  CACHE BOOL "" FORCE)
    set(SDL_SHARED       OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS        OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES     OFF CACHE BOOL "" FORCE)

    option(ENABLE_SANITIZERS "Enable ASan + UBSan" OFF)

    # --- SDL3_image ---
#    set(SDLIMAGE_VENDORED ON  CACHE BOOL "" FORCE)  # wbudowane libpng/libjpeg itd.
#    set(SDLIMAGE_INSTALL  OFF CACHE BOOL "" FORCE)
#    set(SDLIMAGE_SAMPLES  OFF CACHE BOOL "" FORCE)
#    set(SDLIMAGE_TESTS    OFF CACHE BOOL "" FORCE)
#    set(SDLIMAGE_AVIF     OFF CACHE BOOL "" FORCE)
#    set(SDLIMAGE_JXL      OFF CACHE BOOL "" FORCE)
#    set(SDLIMAGE_TIF      OFF CACHE BOOL "" FORCE)
#    set(SDLIMAGE_WEBP     OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
            SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG        ${SDL_GIT_TAG}
            GIT_SHALLOW    TRUE
            EXCLUDE_FROM_ALL
    )

    FetchContent_Declare(
            SDL3_image
            GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
            GIT_TAG        ${SDLIMAGE_GIT_TAG}
            GIT_SHALLOW    TRUE
            EXCLUDE_FROM_ALL
    )

    FetchContent_Declare(
            imgui
            GIT_REPOSITORY https://github.com/ocornut/imgui.git
            GIT_TAG        ${IMGUI_GIT_TAG}
            GIT_SHALLOW    TRUE
    )

    FetchContent_Declare(
            glm
            GIT_REPOSITORY https://github.com/g-truc/glm
            GIT_TAG        ${GLM_GIT_TAG}
            GIT_SHALLOW    TRUE
    )

    FetchContent_Declare(
            rmlui
            GIT_REPOSITORY https://github.com/mikke89/RmlUi.git
            GIT_TAG        6.1
            GIT_SHALLOW    TRUE
    )

    # SDL3 musi być przed SDL3_image
    FetchContent_MakeAvailable(SDL3 imgui glm rmlui )
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SDL3_image)

    # --- Dear ImGui ---
    add_library(imgui STATIC
            ${imgui_SOURCE_DIR}/imgui.cpp
            ${imgui_SOURCE_DIR}/imgui_draw.cpp
            ${imgui_SOURCE_DIR}/imgui_tables.cpp
            ${imgui_SOURCE_DIR}/imgui_widgets.cpp
            ${imgui_SOURCE_DIR}/imgui_demo.cpp                          # opcjonalne
            ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
            ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp    # dla SDL_Renderer
    )

    target_include_directories(imgui PUBLIC
            ${imgui_SOURCE_DIR}
            ${imgui_SOURCE_DIR}/backends
    )
    target_link_libraries(imgui PUBLIC SDL3::SDL3)

    set(ASSETS_DIR ${CMAKE_SOURCE_DIR}/assets)
    file(GLOB_RECURSE ASSET_FILES ${ASSETS_DIR}/*)


    add_executable(game
            src/main.cpp
            src/game.cpp
            src/game.hpp
            src/objects/game_object.hpp
            src/objects/game_object.cpp
            src/Texture_atlas.hpp
            src/utils/textureUtils.hpp
            src/utils/PerlinNoise.hpp
            src/world/chunk.cpp
            src/world/chunk.hpp
            src/world/world.cpp
            src/world/world.hpp
            src/objects/player/player.cpp
            src/objects/player/player.hpp
            src/objects/tree.cpp
            src/objects/tree.hpp
            src/objects/IHittable.hpp
            src/utils/math_utils.hpp
            src/items/item.hpp
            src/items/item.cpp
            src/items/ItemDictionary.cpp

            src/rml/backends/RmlUi_Platform_SDL.cpp
            src/rml/backends/RmlUi_Platform_SDL.h
            src/rml/backends/RmlUi_Renderer_SDL.cpp
            src/rml/backends/RmlUi_Renderer_SDL.cpp
    )

    target_include_directories(game PRIVATE
            ${CMAKE_SOURCE_DIR}/src/rml/backends
    )

    target_compile_definitions(game PRIVATE
            RMLUI_SDL_VERSION_MAJOR=3
    )

    target_link_libraries(game PRIVATE
            SDL3::SDL3
            SDL3_image::SDL3_image
            imgui
            glm
            RmlUi::RmlUi
    )

    add_custom_command(TARGET game POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:game>/assets
    )