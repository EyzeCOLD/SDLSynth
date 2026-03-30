cmake_minimum_required(VERSION 3.10)
project(SDLSynth)

include(FetchContent)
FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.2
)
FetchContent_MakeAvailable(SDL3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(
	${PROJECT_NAME}
	src/main.c 
	src/voice.c 
	src/waves.c
	src/keys.c
)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
	    $<TARGET_FILE_DIR:${PROJECT_NAME}>
)
