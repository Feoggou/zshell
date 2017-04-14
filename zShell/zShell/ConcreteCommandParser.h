#pragma once

#include "CommandParser.h"

#include <string>
#include <memory>


namespace Zen {

class CommandInterface;


//TODO: Consider instead CommandParserImpl<TCommandInterface> with CommandParserImpl<MockCommandInterface>
class CommandParserImpl final : public CommandParser
{
public:
    CommandParserImpl(std::shared_ptr<CommandInterface> cif = nullptr);
    void setScriptContent(const std::string& content) override { scriptContent = content; }
    Command* readNext() override;

private:
    bool beginsWithCommand(const std::string& cmdName);
    std::string readCommandArgs(const std::string& cmdName);

private:
    std::string scriptContent;
    std::shared_ptr<Zen::CommandInterface> cif;
};
}
