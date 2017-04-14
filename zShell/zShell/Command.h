#pragma once

#include <string>


namespace Zen {
class Command {
public:
    virtual int execute(std::string&) = 0;
    virtual std::string arguments() const = 0;
    virtual void setArguments(const std::string&) = 0;
    virtual std::string name() const = 0;
};

}
