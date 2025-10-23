cmake_minimum_required(VERSION 3.15)
project(raylib_c LANGUAGES C CXX)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include(FetchContent)

add_definitions(
    -DDOUBLE_PRECISION=ON
    -DOBJECT_LAYER_BITS=32
) # If you choose a fixed size

#================================================
# Fetch raylib
#================================================
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
    USES_TERMINAL_DOWNLOAD TRUE
)
FetchContent_MakeAvailable(raylib)
#================================================
# raygui
#================================================
# FetchContent_Declare(
#     raygui
#     GIT_REPOSITORY https://github.com/raysan5/raygui.git
#     GIT_TAG 4.0
#     GIT_SHALLOW TRUE
#     USES_TERMINAL_DOWNLOAD TRUE
# )
# FetchContent_MakeAvailable(raygui)
#================================================
# FLECS
#================================================
# FetchContent_Declare(
#     flecs
#     GIT_REPOSITORY https://github.com/SanderMertens/flecs.git
#     GIT_TAG v4.1.1
#     GIT_SHALLOW TRUE
# )
# FetchContent_MakeAvailable(flecs)
#================================================
# STB
#================================================
# FetchContent_Declare(
#     stb
#     GIT_REPOSITORY https://github.com/nothings/stb.git
#     GIT_TAG        master
#     EXCLUDE_FROM_ALL #this disable build?
#     GIT_SHALLOW TRUE
#     USES_TERMINAL_DOWNLOAD TRUE
# )
# FetchContent_MakeAvailable(stb)
#================================================
# joltc
#================================================
FetchContent_Declare(
    joltc
    GIT_REPOSITORY https://github.com/SecondHalfGames/JoltC.git
    # GIT_TAG        03de4376423e57347826f4ed142094a5e8cad694 #  Aug 5, nope
    # GIT_TAG        5b6edf2f40683a7e88370b8167eece881e5a6ac4 #  Aug 5
    # GIT_TAG        44f344133946804f9fb768f8fe0b743c76de3d28 #  committed on Jun 25
    # GIT_TAG        5e56ea238ee36a89397db6b1fdab20eedab2bddc # nope
    GIT_TAG        412b7250d030a7f3948b633ac678f6cc09b6d0ae # pass
    # GIT_TAG        e6990ffe5a8958a180ad43b810554a4b0504400e # nope
    # GIT_TAG        main
    # EXCLUDE_FROM_ALL #this disable build?
    # GIT_SHALLOW TRUE
    USES_TERMINAL_DOWNLOAD TRUE
)
FetchContent_MakeAvailable(joltc)

set(EXAMPLE_APP ON) #ON OFF bool
if(${EXAMPLE_APP})
    message(STATUS "EXPORT APP")
    # add_definitions(-DJPC_ContactPointsCapacity=16) # If you choose a fixed size
    set(APP_NAME rl_physics)
    set(SRC_FILES
        
    )
    add_executable(${APP_NAME}
        # icon.rc
        # examples/c/raylib_flecs_models.c 
        # src/main.c 
        # src/main_jolt.c 
        src/raylib_jolt.c 
    )
    # Link libs for application
    target_link_libraries(${APP_NAME} PRIVATE 
        raylib                                          # raylib
        # custom_cimgui                                 # cimgui
        # lua                                             # lua
        # flecs                                           # flecs
        # cglm                                            # 
        joltc
    )
    # Include directories for the application
    target_include_directories(${APP_NAME} PUBLIC
        ${PROJECT_SOURCE_DIR}/include                       # include
        # ${lua_SOURCE_DIR}                                 # lua
        # ${cimgui_SOURCE_DIR}                              # imgui
        # ${cimgui_SOURCE_DIR}/imgui                        # imgui
        ${raylib_SOURCE_DIR}/src                            # raylib include
        # ${raylib_SOURCE_DIR}/src/external/glfw/include    # glfw
        # ${enet_SOURCE_DIR}/include                        # enet
        # ${stb_SOURCE_DIR}                                 # stb
        # ${raygui_SOURCE_DIR}/src                            # raygui
        # ${cglm_SOURCE_DIR}/include                        # clgm
        ${joltc_SOURCE_DIR}                                 # joltc
    )

    # Set compile definitions for the application
    # this will enable for cimgui windows and graphics defines
    target_compile_definitions(${APP_NAME} PRIVATE
        # CIMGUI_DEFINE_ENUMS_AND_STRUCTS=1       # cimgui
        # IMGUI_DISABLE_OBSOLETE_FUNCTIONS=1      # imgui
        # CIMGUI_USE_GLFW=1                       # cimgui glfw
        # CIMGUI_USE_OPENGL3=1                    # cimgui opengl 330
        # ENET_IMPLEMENTATION=1                   #enet
    )
    # Windows-specific settings
    if(WIN32)
        # ws2_32 # network
        target_link_libraries(${APP_NAME} PRIVATE 
            ws2_32 
            gdi32 
            user32 
            shell32
        )
        target_link_options(${APP_NAME} PRIVATE
            -static-libgcc
            -static-libstdc++  # Uncomment if C++ code is used
            -static           # Avoid full static linking to prevent issues with system libraries
        )
    endif()
endif()





