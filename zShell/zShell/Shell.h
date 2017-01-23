#pragma once

#include <string>

namespace Zen {

class Shell
{
public:
    virtual ~Shell() {}

    virtual std::string readFile(const std::string& fileName) = 0;
    virtual int execute(const std::string& scriptContent, std::string& stdOutContent) = 0;
    virtual void outputToStdout(const std::string& message) = 0;

    int runScript(const std::string& scriptFile)
    {
        std::string content = readFile(scriptFile);
        std::string stdOutContent;

        int exitCode = execute(content, stdOutContent);
        outputToStdout(stdOutContent);

        return exitCode;
    }
};

}
