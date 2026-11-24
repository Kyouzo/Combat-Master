#include "FieldFinder.hpp"
#include "il2cpp_resolver.hpp"
#include < algorithm> // ADD THIS LINE
#include <cctype>     // ADD THIS LINE
FieldSearchResult FieldFinder::FindField(const char *className, const char *fieldName)
{
    FieldSearchResult result;

    if (!className || !fieldName || !*className || !*fieldName)
    {
        result.error = "Invalid class name or field name";
        return result;
    }

    Unity::il2cppClass *klass = IL2CPP::Class::Find(className);
    if (!klass)
    {
        result.error = "Class not found: ";
        result.error += className;
        return result;
    }

    void *iterator = nullptr;
    while (true)
    {
        Unity::il2cppFieldInfo *field = IL2CPP::Class::GetFields(klass, &iterator);
        if (!field)
            break;

        if (!field->m_pName)
            continue;

        if (strcmp(field->m_pName, fieldName) == 0)
        {
            result.found = true;
            result.offset = field->m_iOffset;

            // Get type name
            if (field->m_pType)
            {
                result.type = IL2CPP::Dumper2::GetTypeName(field->m_pType);
            }
            else
            {
                result.type = "Unknown";
            }

            return result;
        }
    }

    result.error = "Field not found in class";
    return result;
}

std::vector<FieldInfo> FieldFinder::GetAllFields(const char *className)
{
    std::vector<FieldInfo> fields;

    if (!className || !*className)
        return fields;

    Unity::il2cppClass *klass = IL2CPP::Class::Find(className);
    if (!klass)
        return fields;

    void *iterator = nullptr;
    while (true)
    {
        Unity::il2cppFieldInfo *field = IL2CPP::Class::GetFields(klass, &iterator);
        if (!field)
            break;

        if (!field->m_pName)
            continue;

        FieldInfo info;
        info.name = field->m_pName;
        info.offset = field->m_iOffset;
        info.isStatic = (field->m_iOffset == -1); // Static fields typically have offset -1

        if (field->m_pType)
        {
            info.type = IL2CPP::Dumper2::GetTypeName(field->m_pType);
        }
        else
        {
            info.type = "Unknown";
        }

        fields.push_back(info);
    }

    return fields;
}

std::vector<std::string> FieldFinder::FindClassesByName(const char *partialName)
{
    std::vector<std::string> results;

    if (!partialName || !*partialName)
        return results;

    std::string searchLower = partialName;
    std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);

    size_t assemblyCount = 0;
    Unity::il2cppAssembly **assemblies = IL2CPP::Domain::GetAssemblies(&assemblyCount);

    if (!assemblies || assemblyCount == 0)
        return results;

    for (size_t i = 0; i < assemblyCount; i++)
    {
        Unity::il2cppAssembly *assembly = assemblies[i];
        if (!assembly || !assembly->m_pImage)
            continue;

        Unity::il2cppImage *image = assembly->m_pImage;

        size_t classCount = reinterpret_cast<size_t(IL2CPP_CALLING_CONVENTION)(void *)>(IL2CPP::Data.Functions.m_pImageGetClassCount)(image);

        for (size_t j = 0; j < classCount; j++)
        {
            Unity::il2cppClass *klass = reinterpret_cast<Unity::il2cppClass *(IL2CPP_CALLING_CONVENTION)(void *, size_t)>(IL2CPP::Data.Functions.m_pImageGetClass)(image, j);

            if (!klass || !klass->m_pName)
                continue;

            std::string fullName;
            if (klass->m_pNamespace && klass->m_pNamespace[0])
            {
                fullName = std::string(klass->m_pNamespace) + "." + klass->m_pName;
            }
            else
            {
                fullName = klass->m_pName;
            }

            std::string fullLower = fullName;
            std::transform(fullLower.begin(), fullLower.end(), fullLower.begin(), ::tolower);

            if (fullLower.find(searchLower) != std::string::npos)
            {
                results.push_back(fullName);
            }
        }
    }

    return results;
}