cmake_minimum_required(VERSION 3.20)
project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_compile_options(-Wall -Werror)

# Every .cpp file inside a day folder (01, 02, ..., 12) becomes its own
# executable, named after the file (e.g. 01/d01p01.cpp -> d01p01).
# Each executable also gets a `run_<name>` target that runs it with the day
# folder as the working directory, so inputs can be opened by relative path.
# New folders/files are picked up automatically on the next build.
file(GLOB day_dirs LIST_DIRECTORIES true RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
     CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/[0-9][0-9])

foreach(day IN LISTS day_dirs)
    set(day_dir ${CMAKE_CURRENT_SOURCE_DIR}/${day})
    if(NOT IS_DIRECTORY ${day_dir})
        continue()
    endif()

    file(GLOB sources CONFIGURE_DEPENDS ${day_dir}/*.cpp)
    foreach(src IN LISTS sources)
        get_filename_component(name ${src} NAME_WE)

        if(TARGET ${name})
            message(FATAL_ERROR
                "Duplicate puzzle name '${name}' (${day}/${name}.cpp). "
                "File names must be unique across all days.")
        endif()

        add_executable(${name} ${src})
        target_include_directories(${name} PRIVATE ${day_dir})
        # Absolute path to the day's folder, usable from code as DAY_DIR.
        target_compile_definitions(${name} PRIVATE DAY_DIR="${day_dir}")
        if(MSVC)
            target_compile_options(${name} PRIVATE /W4)
        else()
            target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
        endif()

        add_custom_target(run_${name}
            COMMAND $<TARGET_FILE:${name}>
            DEPENDS ${name}
            WORKING_DIRECTORY ${day_dir}
            USES_TERMINAL)
    endforeach()
endforeach()
