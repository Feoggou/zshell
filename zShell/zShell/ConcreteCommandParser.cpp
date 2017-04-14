#include "ConcreteCommandParser.h"

#include "ConcreteCommandInterface.h"

#include "EchoCommand.h"
#include "ExitCommand.h"
#include "CreateCommand.h"


Zen::CommandParserImpl::CommandParserImpl(std::shared_ptr<CommandInterface> cif_)
    : cif { cif_ }
{
    if (!cif)
    {
        cif.reset(new Zen::ConcreteCommandInterface);
    }
}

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
    if (scriptContent.empty())
        return nullptr;

    std::string cmdName = cif->readCommandName(scriptContent);

    if (cmdName.empty())
    {
        //ATM the only time this happens is: "cmd <args>\n\n\n"
        return nullptr;
    }

    std::string content = cif->getCommandFile(cmdName);
    Zen::Command* p = cif->getCommandInterface(content);

    std::string arguments = cif->readCommandArgs(cmdName, scriptContent);
    p->setArguments(arguments);

    size_t toErase = cmdName.length() + 1; // 1 = for last '\n'

    if (!arguments.empty())
        toErase += arguments.length() + 1; //1 = for intermediary ' '

    scriptContent.erase(0, toErase);

    return p;
}
