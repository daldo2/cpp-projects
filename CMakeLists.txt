cmake_minimum_required(VERSION 3.20)

project(cpp_projects LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(stack)
add_subdirectory(Stack_cpp)
add_subdirectory(Complex_numbers)
add_subdirectory(Polynomial)
add_subdirectory(Matrix)
add_subdirectory(Map)
add_subdirectory(Playlist)
# Example solutions for the Playlist practice task; built only when present locally.
foreach(practice_dir Playlist_60 Playlist_100)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${practice_dir}/CMakeLists.txt)
        add_subdirectory(${practice_dir})
    endif()
endforeach()
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/Pacman/CMakeLists.txt)
    add_subdirectory(Pacman)
endif()
# lecture_examples/ is not in the repository; build it only when present locally.
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/lecture_examples/CMakeLists.txt)
    add_subdirectory(lecture_examples)
endif()

find_program(VALGRIND_EXECUTABLE valgrind)

set(VALGRIND_TARGETS stack_c stack_cpp complex_numbers poly matrix map)
foreach(practice_target playlist playlist_60 playlist_100)
    if(TARGET ${practice_target})
        list(APPEND VALGRIND_TARGETS ${practice_target})
    endif()
endforeach()

if(VALGRIND_EXECUTABLE)
    foreach(program_target IN LISTS VALGRIND_TARGETS)
        add_custom_target(valgrind_${program_target}
            COMMAND ${VALGRIND_EXECUTABLE}
                --leak-check=full
                --show-leak-kinds=all
                --track-origins=yes
                --errors-for-leak-kinds=all
                --error-exitcode=1
                $<TARGET_FILE:${program_target}>
            DEPENDS ${program_target}
            WORKING_DIRECTORY $<TARGET_FILE_DIR:${program_target}>
            USES_TERMINAL
            VERBATIM
        )
    endforeach()
else()
    message(WARNING "Valgrind was not found; valgrind_* targets will not be available")
endif()
