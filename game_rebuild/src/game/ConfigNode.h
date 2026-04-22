#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <stdexcept>

struct ConfigNode {
    std::string name; // Name of the block or key
    std::string value; // Value if it's a key-value pair
    std::vector<std::shared_ptr<ConfigNode>> children;
    std::unordered_map<std::string, std::shared_ptr<ConfigNode>> childrenMap;
    
    // Helper to get nested value quickly
    std::string getString(const std::string& key, const std::string& fallback = "") const {
        auto it = childrenMap.find(key);
        if (it != childrenMap.end()) return it->second->value;
        return fallback;
    }
    
    int getInt(const std::string& key, int fallback = 0) const {
        std::string val = getString(key);
        if (val.empty()) return fallback;
        try { return std::stoi(val); } catch (...) { return fallback; }
    }

    float getFloat(const std::string& key, float fallback = 0.0f) const {
        std::string val = getString(key);
        if (val.empty()) return fallback;
        try { return std::stof(val); } catch (...) { return fallback; }
    }
    
    void addChild(std::shared_ptr<ConfigNode> child) {
        children.push_back(child);
        if (!child->name.empty()) {
            childrenMap[child->name] = child;
        }
    }
};
