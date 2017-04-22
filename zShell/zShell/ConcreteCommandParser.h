#pragma once

#include "CommandParser.h"

#include <string>
#include <memory>


namespace Zen {

class CommandInterface;


//TODO: Consider changing CommandParserImpl<MockCommandInterface> with CommandParserImpl<TCommandInterface>
class CommandParserImpl final : public CommandParser
{
public:
    explicit CommandParserImpl(std::shared_ptr<CommandInterface> cif = nullptr);

    void setScriptContent(const std::string& content) override { scriptContent = content; }
    std::unique_ptr<Command> readNext() override;

private:
    std::string readCommandArgs(const std::string& cmdName);

private:
    std::string scriptContent;
    std::shared_ptr<Zen::CommandInterface> cif;
};
}
