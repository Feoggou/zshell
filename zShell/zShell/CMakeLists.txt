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

project (zShell VERSION 0.0.0.0)

# TODO: rename console project to "zshell" and the library to "libzShell"
InitLib()

list(APPEND G_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}/zLib" "${CMAKE_SOURCE_DIR}/modules" "${CMAKE_SOURCE_DIR}/modules/fs" "${CMAKE_SOURCE_DIR}/modules/con")
list(APPEND G_LINK_TARGETS zLib fs)

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/Config.h.in" "${CMAKE_BINARY_DIR}/Generated/Config.h")

CreateProject(zShell)
