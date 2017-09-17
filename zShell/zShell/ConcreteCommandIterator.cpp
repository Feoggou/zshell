#include "ConcreteCommandIterator.h"

#include "ConcreteCommandInterface.h"

#include "EchoCommand.h"
#include "ExitCommand.h"
#include "CreateCommand.h"


Zen::ConcreteCommandIterator::ConcreteCommandIterator(std::shared_ptr<CommandInterface> cif_)
    : cif { cif_ }
{
    if (!cif)
    {
        cif.reset(new Zen::ConcreteCommandInterface);
    }
}

std::unique_ptr<Zen::Command> Zen::ConcreteCommandIterator::readNext()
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
    std::unique_ptr<Zen::Command> p { cif->buildCommandInterface(content) };

    std::string arguments = cif->readCommandArgs(cmdName, scriptContent);
    p->setArguments(arguments);

    size_t toErase = cmdName.length() + 1; // 1 = for last '\n'

    if (!arguments.empty())
        toErase += arguments.length() + 1; //1 = for intermediary ' '

    scriptContent.erase(0, toErase);

    return p;
}
