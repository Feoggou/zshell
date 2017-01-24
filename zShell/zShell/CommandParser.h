#pragma once

#include <string>


namespace Zen {
class Command;

class CommandParser
{
public:
    virtual ~CommandParser() {}

    virtual void setScriptContent(const std::string&) = 0;
    virtual Command* readNext() = 0;
};

}
