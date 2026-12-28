# Root build file: the "go.mod" of this repo.
# It sets global options and lists every module (library) in the project.
cmake_minimum_required(VERSION 3.20)
project(embedded_foundations C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # lets clangd / VS Code understand the code

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Strict warnings for OUR code (not for third-party code like Unity).
function(ef_strict_warnings target)
  target_compile_options(${target} PRIVATE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion
    -Wcast-align -Wstrict-prototypes -Werror)
endfunction()

# Sanitizers catch memory bugs in host (PC/Mac) debug builds.
function(ef_sanitizers target)
  if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g3 -O0)
    target_link_options(${target} PRIVATE -fsanitize=address,undefined)
  endif()
endfunction()

# Unity test framework (git submodule in third_party/unity).
add_subdirectory(third_party/unity)

enable_testing()

# --- Modules: add one line per new library ---
add_subdirectory(libs/bits)
add_subdirectory(libs/filter)
# add_subdirectory(libs/strutil)   # Week 1
# add_subdirectory(libs/ringbuf)   # Week 4
