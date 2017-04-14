#pragma once

#include "CommandInterface.h"

#include <memory>

namespace Zen {

class TextFile;

class ConcreteCommandInterface: public CommandInterface
{
public:
    explicit ConcreteCommandInterface(std::shared_ptr<TextFile> textFile = nullptr);

    std::string readCommandName(const std::string& text) override;
    std::string readCommandArgs(const std::string& cmdName, std::__cxx11::string content) override;
    std::string getCommandFile(const std::string& commandName) override;
    Zen::Command* getCommandInterface(const std::string& content) override;

    std::shared_ptr<TextFile> textFile;
};

}
