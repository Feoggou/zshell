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

#include <boost/filesystem.hpp>

std::string Zen::ZShell::readFile(const std::string& fileName)
{
    std::ifstream stream(fileName);
    std::string content, line;

    if (!boost::filesystem::exists(fileName)) {
        std::string errorMsg = "File '" + fileName + "' does not exist";
        throw std::runtime_error(errorMsg);
    }

    while (std::getline(stream, line))
        content += line;

    return content;
}

std::string Zen::ZShell::execute(const std::string& scriptContent)
{
    std::string message = scriptContent.substr(std::string("echo ").length());
    return message;
}

void Zen::Shell::runScript(const std::string& scriptFile)
{
    std::string content = readFile(scriptFile);
    std::string msg = execute(content);
    outputToStdout(msg);
}

void Zen::ZShell::outputToStdout(const std::string &message)
{
    std::cout << message << std::endl;
}
