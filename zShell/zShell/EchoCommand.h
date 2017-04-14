#pragma once

#include "Command.h"

#include <string>

namespace Zen {
// NOTE: Could refactor both Echo and Exit into a 'BaseCommand' abstract class,
//       but these are temporary classes (will be read from a script file)
class EchoCommand: public Command
{
public:
    EchoCommand(const std::string& args)
        : args(args)
    {}

    int execute(std::string& stdOut) override { stdOut += args + '\n'; return 0; }
    std::string arguments() const override { return args; }
    void setArguments(const std::string& arguments) override { args = arguments; }
    std::string name() const override { return cmdName; }

private:
    std::string args;
    static const std::string cmdName;
};

}
