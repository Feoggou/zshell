#pragma once

#include "Command.h"

#include <string>

namespace Zen {
// NOTE: Could refactor into a 'BaseCommand' abstract class,
//       but this is a temporary class (will be read from a script file)
class CreateCommand: public Command
{
public:
    //TODO: should not need the args - these should be computed separately
    CreateCommand(const std::string& args)
        : args(args)
    {}

    int execute(std::string& stdOutContent) override;
    std::string arguments() const override { return args; }
    void setArguments(const std::string& arguments) override { args = arguments; }
    std::string name() const override { return cmdName; }

private:
    std::string args;
    static const std::string cmdName;
};

}
