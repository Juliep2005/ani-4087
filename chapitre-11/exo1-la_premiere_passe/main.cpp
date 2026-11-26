#include <cctype>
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

    std::string line;
    std::getline(std::cin, line);
    std::vector<std::string> lines;
    lines.reserve(lineCount);
    for (std::size_t i = 0; i < lineCount; ++i)
    {
        std::getline(std::cin, line);
        lines.push_back(line);
    }

    std::size_t headerCount = 0;
    std::set<std::string> seenVariables;
    std::vector<std::string> variables;
    for (const std::string& sourceLine : lines)
    {
        std::size_t first = sourceLine.find_first_not_of(" \t");
        if (first == std::string::npos ||
            sourceLine.compare(first, 2, "//") != 0)
        {
            break;
        }

        ++headerCount;
        for (std::size_t position = first; position + 3 < sourceLine.size();
             ++position)
        {
            if (sourceLine.compare(position, 3, "NK_") != 0 ||
                (position > 0 && isWordCharacter(sourceLine[position - 1])))
            {
                continue;
            }

            std::size_t end = position + 3;
            while (end < sourceLine.size() &&
                   isVariableCharacter(sourceLine[end]))
            {
                ++end;
            }
            if (end == position + 3 || end >= sourceLine.size() ||
                sourceLine[end] != '=')
            {
                continue;
            }

            std::string name = sourceLine.substr(position, end - position);
            if (seenVariables.insert(name).second)
            {
                variables.push_back(name);
            }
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
