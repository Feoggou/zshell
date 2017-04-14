#pragma once

#include <string>

namespace Zen {

class Command;

class CommandInterface
{
public:
    virtual ~CommandInterface() {}

    virtual std::string readCommandName(const std::string& line) = 0;
    virtual std::string readCommandArgs(const std::string& cmdName, std::string content) = 0;
    virtual std::string getCommandFile(const std::string& commandName) = 0;
    virtual Zen::Command* getCommandInterface(const std::string& content) = 0;
};

}
