#pragma once

#include "CommandParser.h"

#include <string>


namespace Zen {
class CommandParserImpl final : public CommandParser
{
public:
    void setScriptContent(const std::string& content) override { scriptContent = content; }
    Command* readNext() override;

private:
    bool beginsWithCommand(const std::string& cmdName);
    std::string readCommandArgs(const std::string& cmdName);

private:
    std::string scriptContent;
};
}
