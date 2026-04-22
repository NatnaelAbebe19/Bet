#pragma once
#include "ConfigNode.h"
#include <string>

class ConfigParser {
public:
    static std::shared_ptr<ConfigNode> parseFile(const std::string& filepath);
    static std::shared_ptr<ConfigNode> parseString(const std::string& content);
};
