cmake_minimum_required(VERSION 3.21)
project(adventOfCode2026 CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

add_subdirectory(common)

file(GLOB DAY_DIRS CONFIGURE_DEPENDS LIST_DIRECTORIES true
     ${CMAKE_SOURCE_DIR}/days/day*)

foreach(dir ${DAY_DIRS})
  if(IS_DIRECTORY ${dir})
    get_filename_component(day ${dir} NAME)
    file(GLOB srcs CONFIGURE_DEPENDS ${dir}/*.cpp)
    if(srcs)
      add_executable(${day} ${srcs})
      target_link_libraries(${day} PRIVATE aoc_common)
      set(gen_dir ${CMAKE_BINARY_DIR}/generated/${day})
      file(CONFIGURE OUTPUT ${gen_dir}/day.hpp CONTENT [[
#pragma once
#include <string_view>

namespace day {
inline constexpr std::string_view dir = "@dir@";
}
]] @ONLY)
      target_include_directories(${day} PRIVATE ${gen_dir})
    endif()
  endif()
endforeach()
