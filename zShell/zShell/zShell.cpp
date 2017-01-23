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
#include <sstream>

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

int Zen::ZShell::execute(const std::string& scriptContent, std::string& stdOutContent)
{
    std::string echo = "echo";

    if (0 == scriptContent.compare(0, 4, echo)) {
        stdOutContent = scriptContent.substr(echo.length() + 1);
    } else {
        std::string exitCommand;
        int exitCode = 0;
        std::istringstream iss(scriptContent);

        iss >> exitCommand;
        iss >> exitCode;

        return exitCode;
    }

    return 0;
}

int Zen::Shell::runScript(const std::string& scriptFile)
{
    std::string content = readFile(scriptFile);
    std::string stdOutContent;

    int exitCode = execute(content, stdOutContent);
    outputToStdout(stdOutContent);

    return exitCode;
}

void Zen::ZShell::outputToStdout(const std::string &message)
{
    std::cout << message << std::endl;
}
