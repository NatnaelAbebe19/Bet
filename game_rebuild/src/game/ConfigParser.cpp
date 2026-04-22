#include "ConfigParser.h"
#include <fstream>
#include <sstream>
#include <cctype>

enum class TokenType { IDENTIFIER, STRING, EQUALS, BRACE_OPEN, BRACE_CLOSE, EOFT, UNKNOWN };

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
    std::string src;
    size_t pos = 0;
public:
    Lexer(const std::string& s) : src(s) {}

    Token next() {
        while (pos < src.size()) {
            char c = src[pos];
            if (std::isspace(c)) { pos++; continue; }
            if (c == '#') { 
                while (pos < src.size() && src[pos] != '\n') pos++; 
                continue; 
            }
            if (c == '{') { pos++; return {TokenType::BRACE_OPEN, "{"}; }
            if (c == '}') { pos++; return {TokenType::BRACE_CLOSE, "}"}; }
            if (c == '=') { pos++; return {TokenType::EQUALS, "="}; }
            if (c == '"') {
                std::string s;
                pos++; // skip "
                while (pos < src.size() && src[pos] != '"') {
                    s += src[pos++];
                }
                if (pos < src.size()) pos++; // skip closing "
                return {TokenType::STRING, s};
            }
            if (std::isalnum(c) || c == '_' || c == '.' || c == '+' || c == '-') {
                std::string id;
                while (pos < src.size() && (std::isalnum(src[pos]) || src[pos] == '_' || src[pos] == '.' || src[pos] == '+' || src[pos] == '-')) {
                    id += src[pos++];
                }
                return {TokenType::IDENTIFIER, id};
            }
            // Catch anything else as identifier to be robust for malformed names
            std::string unknown;
            while(pos < src.size() && !std::isspace(src[pos]) && src[pos] != '{' && src[pos] != '}' && src[pos] != '=' && src[pos] != '"') {
                unknown += src[pos++];
            }
            return {TokenType::IDENTIFIER, unknown};
        }
        return {TokenType::EOFT, ""};
    }
};

class Parser {
    Lexer lex;
    Token curr;
    
    void advance() { curr = lex.next(); }
    
public:
    Parser(const std::string& s) : lex(s) { advance(); }
    
    std::shared_ptr<ConfigNode> parseBlock(const std::string& blockName) {
        auto node = std::make_shared<ConfigNode>();
        node->name = blockName;
        
        while (curr.type != TokenType::EOFT && curr.type != TokenType::BRACE_CLOSE) {
            if (curr.type == TokenType::IDENTIFIER || curr.type == TokenType::STRING) {
                std::string key = curr.value;
                advance();
                
                if (curr.type == TokenType::EQUALS) {
                    advance(); // skip =
                    if (curr.type == TokenType::IDENTIFIER || curr.type == TokenType::STRING) {
                        auto child = std::make_shared<ConfigNode>();
                        child->name = key;
                        child->value = curr.value;
                        node->addChild(child);
                        advance();
                    }
                } else if (curr.type == TokenType::BRACE_OPEN) {
                    advance(); // skip {
                    node->addChild(parseBlock(key));
                    if (curr.type == TokenType::BRACE_CLOSE) advance();
                } else if (curr.type == TokenType::IDENTIFIER || curr.type == TokenType::STRING) {
                    // Implicit list element or standalone key like 'Play { ... }'
                    // The main game cfg format has 'Play { ... }' etc. handled by the BRACE_OPEN check above.
                    // If it just has independent keys like 'Banner=""', it gets processed inside.
                    // But if it's 'HomeStartsLeft=true' it fits EQUALS.
                    // If it's a sequence of objects with numbers like '1 { ... } 2 { ... }' the next token is { which connects.
                }
            } else {
                advance();
            }
        }
        return node;
    }
};

std::shared_ptr<ConfigNode> ConfigParser::parseString(const std::string& content) {
    Parser p(content);
    return p.parseBlock("root");
}

std::shared_ptr<ConfigNode> ConfigParser::parseFile(const std::string& filepath) {
    std::ifstream ifs(filepath);
    if (!ifs.is_open()) return nullptr;
    std::stringstream buffer;
    buffer << ifs.rdbuf();
    return parseString(buffer.str());
}
