#ifndef IPARSER_HPP
#define IPARSER_HPP

#include <string>

class IConfigParser {
public:
    virtual ~IConfigParser() = default;
    virtual bool parse(const std::string& filePath) = 0;
};


#endif