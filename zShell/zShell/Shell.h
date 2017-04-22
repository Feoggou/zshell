#pragma once

#include <string>
#include <memory>

namespace Zen {

class TextFile;

class Shell
{
public:
    explicit Shell(std::shared_ptr<TextFile> textFile = nullptr);
    virtual ~Shell() {}

    virtual int execute(const std::string& scriptContent, std::string& stdOutContent) = 0;
    virtual void outputToStdout(const std::string& message) = 0;

    int runScript(const std::string& scriptFile);

protected:
    std::shared_ptr<TextFile> textFile;
};

}
