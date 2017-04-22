#include "ConcreteCommandInterface.h"

#include "zLib/ConcreteTextFile.h"

#include "CreateCommand.h"
#include "EchoCommand.h"
#include "ExitCommand.h"

#include <stdexcept>
#include <iostream>
#include <cassert>


Zen::ConcreteCommandInterface::ConcreteCommandInterface(std::shared_ptr<TextFile> textFile_)
    : textFile { textFile_ }
{
    if (!textFile)
    {
        textFile.reset(new Zen::ConcreteTextFile);
    }
}

std::string Zen::ConcreteCommandInterface::readCommandArgs(const std::string& cmdName, std::string content)
{
    std::string arguments = content.erase(0, cmdName.length() + 1);

    size_t newLine = arguments.find('\n');
    if (newLine != arguments.npos)
    {
        arguments.resize(newLine);
        content.erase(0, newLine + 1);
    }

    return arguments;
}

std::string Zen::ConcreteCommandInterface::readCommandName(const std::string &text)
{
    size_t space = text.find(' ');
    size_t newline = text.find('\n');

    size_t idx = std::min(space, newline);

    return text.substr(0, idx);
}

std::string Zen::ConcreteCommandInterface::getCommandFile(const std::string& commandName)
{
    //TODO: what if builtin command such as 'echo' (atm)?

    std::string cmdName = commandName;

    if (cmdName == "fs@create")
        cmdName = "create";

    if (cmdName != "create" && cmdName != "echo" && cmdName != "exit")
        throw std::runtime_error("Unexpected command: " + cmdName + ". Could not find CIF.");

    //TODO: make path to "ucif" configurable. Either read it from standard place or let the path be set at command line.
    const std::string ucifPath = "/home/zenith/Projects/zshell-build/ucif/"; // TODO
    std::string filePath = ucifPath + cmdName + ".cif";

    assert(textFile);

    return textFile->readAll(filePath);
}

Zen::Command* Zen::ConcreteCommandInterface::getCommandInterface(const std::string& content)
{
    //TODO: reimplement.
    //this is a terribly simplified functionality.

    bool cmdIsCreate = true;
    size_t index = content.find("fs@create", 0);
    if (index == -1)
    {
        index = content.find("echo", 0);
        cmdIsCreate = false;
    }

    bool cmdIsEcho = true;
    if (index == -1)
    {
        index = content.find("exit", 0);
        cmdIsEcho = false;
    }

    if (index == -1)
        return nullptr;

    //TODO: leak?
    //TODO: I think arguments are not being parsed correctly. Have no test for this.
    if (cmdIsCreate)
        return new Zen::CreateCommand("");
    else if (cmdIsEcho)
        return new Zen::EchoCommand("");
    else
        return new Zen::ExitCommand("");
}
