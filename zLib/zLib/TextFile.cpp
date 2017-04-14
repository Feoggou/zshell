#include "TextFile.h"

#include <boost/filesystem.hpp>

#include <fstream>

std::string Zen::ConcreteTextFile::readAll(const std::string& filePath)
{
    //TODO: duplicate of zShell's
    //TODO: have test?

    std::ifstream stream(filePath);

    if (!boost::filesystem::exists(filePath)) {
        std::string errorMsg = "File '" + filePath + "' does not exist";
        throw std::runtime_error(errorMsg);
    }

    std::string content = { std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>() };

    return content;
}
