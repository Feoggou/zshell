/*
*  Copyright 2015 Samuel Ghineț
*  
*  Licensed under the Apache License, Version 2.0 (the "License");
*  you may not use this file except in compliance with the License.
*  You may obtain a copy of the License at
*  
*      http://www.apache.org/licenses/LICENSE-2.0
*  
*  Unless required by applicable law or agreed to in writing, software
*  distributed under the License is distributed on an "AS IS" BASIS,
*  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
*  See the License for the specific language governing permissions and
*  limitations under the License.
*/

#include "zShell.h"

#include <fstream>
#include <iostream>

std::string Zen::ZShell::readFile(const std::string& fileName)
{
    std::ifstream stream(fileName);

    std::string result = { std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>() };
    result.resize(result.size() - 1);

    return result;
}
