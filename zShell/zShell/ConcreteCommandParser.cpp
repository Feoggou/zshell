#include "ConcreteCommandParser.h"

#include "EchoCommand.h"
#include "ExitCommand.h"
#include "CreateCommand.h"


std::string Zen::CommandParserImpl::readCommandArgs(const std::string& cmdName)
{
    std::string arguments = scriptContent.erase(0, cmdName.length() + 1);

    size_t newLine = arguments.find('\n');
    if (newLine != arguments.npos)
    {
        arguments.resize(newLine);
        scriptContent.erase(0, newLine + 1);
    }

    return arguments;
}

bool Zen::CommandParserImpl::beginsWithCommand(const std::string& cmdName)
{
    return (0 == scriptContent.compare(0, cmdName.length(), cmdName));
}

Zen::Command *Zen::CommandParserImpl::readNext()
{
    std::string echo = "echo";
    std::string exit = "exit";
    std::string create = "fs@create";

    std::string arguments;

    if (beginsWithCommand(echo))
    {
        arguments = readCommandArgs(echo);
        return new EchoCommand { arguments };
    }

    else if (beginsWithCommand(exit))
    {
        arguments = readCommandArgs(exit);
        return new ExitCommand { arguments };
    }

    else if (beginsWithCommand(create))
    {
        arguments = readCommandArgs(create);
        return new CreateCommand { arguments };
    }

    return nullptr;
}
