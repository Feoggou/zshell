#include "ConcreteCommandParser.h"

#include "EchoCommand.h"
#include "ExitCommand.h"


Zen::Command *Zen::CommandParserImpl::readNext()
{
    std::string echo = "echo";
    std::string exit = "exit";

    std::string arguments;

    if (0 == scriptContent.compare(0, 4, echo)) {
        arguments = scriptContent.erase(0, echo.length() + 1);

        size_t newLine = arguments.find('\n');
        if (newLine != arguments.npos) {
            arguments.resize(newLine);
            scriptContent.erase(0, newLine + 1);
        }

        return new EchoCommand {arguments};
    } else if (0 == scriptContent.compare(0, 4, exit)) {
        arguments = scriptContent.erase(0, exit.length() + 1);

        size_t newLine = arguments.find('\n');
        if (newLine != arguments.npos) {
            arguments.resize(newLine);
            scriptContent.erase(0, newLine + 1);
        }

        return new ExitCommand {arguments};
    }

    return nullptr;
}
