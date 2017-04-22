#pragma once

#include "Command.h"

#include <string>

namespace Zen {
// NOTE: This is a temporary class (will be read from a script file)
class CreateCommand: public Command
{
public:
    //TODO: should not need the args - these should be computed separately
    CreateCommand(const std::string& args)
        : Command(args)
    {}

    int execute(std::string& stdOutContent) override;

    //TODO: I believe the correct name is "create", not "fs@create". This is "create", not "create file"
    std::string name() const override { return "fs@create"; }
};

}
