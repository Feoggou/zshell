#pragma once

#include "Command.h"

#include <string>

namespace Zen {
// NOTE: Could refactor into a 'BaseCommand' abstract class,
//       but this is a temporary class (will be read from a script file)
class CreateCommand: public Command
{
public:
    CreateCommand(const std::string& args)
        : args(args)
    {}

    int execute(std::string& stdOutContent) override;
    std::string arguments() const override { return args; }
    std::string name() const override { return cmdName; }

private:
    std::string args;
    static const std::string cmdName;
};

}
