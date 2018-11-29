# Copyright 2015 Samuel Ghineț
# 
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# 
#     http://www.apache.org/licenses/LICENSE-2.0
# 
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

cmake_minimum_required (VERSION 3.1)

option(PROJ_LIB_TYPES "Use modules as static libs." "STATIC")
if (NOT PROJ_LIB_TYPES)
    set(PROJ_LIB_TYPES "STATIC")
endif()

message(STATUS "homeDir=${CMAKE_HOME_DIRECTORY}")
message(STATUS "listDir=${CMAKE_CURRENT_LIST_DIR}")

enable_testing()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY    ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY    ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY    ${CMAKE_BINARY_DIR}/bin)

set(CFLAG CMAKE_CXX_FLAGS_DEBUG)

if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang" OR "${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --std=c++17 -fvisibility=hidden -lstdc++fs")
elseif("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
	string(REPLACE "/MD" "/MT" ${CFLAG} "${${CFLAG}}")
	message(STATUS "link flags: ${CMAKE_CXX_FLAGS_DEBUG}")
endif()

add_subdirectory(fs)
add_subdirectory(con)
