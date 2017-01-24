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
    std::string scriptContent;
};
}
