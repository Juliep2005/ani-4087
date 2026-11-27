#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace
{
bool isWordCharacter(char character)
{
    return (character >= 'A' && character <= 'Z') ||
           (character >= 'a' && character <= 'z') ||
           (character >= '0' && character <= '9') || character == '_';
}

bool isVariableCharacter(char character)
{
    return (character >= 'A' && character <= 'Z') ||
           (character >= '0' && character <= '9') || character == '_';
}
}

int main()
{
    std::size_t lineCount = 0;
    if (!(std::cin >> lineCount))
    {
        return 0;
    }

    std::size_t headerCount = 0;
    std::set<std::string> seenVariables;
    std::vector<std::string> variables;
    bool inHeader = true;
    std::string line;
    std::getline(std::cin, line);
    for (std::size_t i = 0; i < lineCount; ++i)
    {
        std::getline(std::cin, line);
        std::size_t first = line.find_first_not_of(" \t");
        const bool isHeader = first != std::string::npos &&
                              first + 1 < line.size() &&
                              line[first] == '/' && line[first + 1] == '/';
        if (!isHeader)
        {
            inHeader = false;
        }
        if (!inHeader)
        {
            continue;
        }

        ++headerCount;
        std::size_t position = first;
        while (position + 3 < line.size())
        {
            const bool startsVariable = line.compare(position, 3, "NK_") == 0;
            const bool hasValidPrefix =
                position == 0 || !isWordCharacter(line[position - 1]);
            if (!startsVariable || !hasValidPrefix)
            {
                ++position;
                continue;
            }

            std::size_t end = position + 3;
            while (end < line.size() && isVariableCharacter(line[end]))
            {
                ++end;
            }
            const bool hasName = end != position + 3;
            const bool hasEquals = end < line.size() && line[end] == '=';
            if (!hasName || !hasEquals)
            {
                ++position;
                continue;
            }

            std::string name = line.substr(position, end - position);
            if (seenVariables.insert(name).second)
            {
                variables.push_back(name);
            }
            position = end + 1;
        }
    }

    std::cout << "ENTETE " << headerCount << '\n';
    std::cout << "IGNOREES " << lineCount - headerCount << '\n';
    if (variables.empty())
    {
        std::cout << "VARIABLE AUCUNE\n";
    }
    else
    {
        for (const std::string& name : variables)
        {
            std::cout << "VARIABLE " << name << '\n';
        }
    }
    const std::size_t percentage =
        lineCount == 0 ? 0 : (100 * headerCount) / lineCount;
    std::cout << "PART " << percentage << '\n';
    return 0;
}
