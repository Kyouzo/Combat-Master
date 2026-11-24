#pragma once
#include <string>
#include <vector>

struct FieldInfo
{
    std::string name;
    std::string type;
    int offset;
    bool isStatic;
    
    FieldInfo() : offset(-1), isStatic(false) {}
};

struct FieldSearchResult
{
    bool found;
    int offset;
    std::string type;
    std::string error;
    
    FieldSearchResult() : found(false), offset(-1) {}
};

class FieldFinder
{
public:
    static FieldSearchResult FindField(const char* className, const char* fieldName);
    static std::vector<FieldInfo> GetAllFields(const char* className);
    static std::vector<std::string> FindClassesByName(const char* partialName);
};