#include <iostream>
#include <string>
#include <vector>

namespace
{
bool isIdentifierCharacter(char character)
{
    return (character >= 'A' && character <= 'Z') ||
           (character >= 'a' && character <= 'z') ||
           (character >= '0' && character <= '9') || character == '_';
}

bool containsIdentifier(const std::string& text, const std::string& name)
{
    std::size_t position = text.find(name);
    while (position != std::string::npos)
    {
        const bool leftBoundary =
            position == 0 || !isIdentifierCharacter(text[position - 1]);
        const std::size_t after = position + name.size();
        const bool rightBoundary =
            after == text.size() || !isIdentifierCharacter(text[after]);
        if (leftBoundary && rightBoundary)
        {
            return true;
        }
        position = text.find(name, position + 1);
    }
    return false;
}
}

int main()
{
    char decisionMarker = '\0';
    std::size_t decisionNameCount = 0;
    if (!(std::cin >> decisionMarker >> decisionNameCount))
    {
        return 0;
    }
    std::vector<std::string> decisionNames(decisionNameCount);
    for (std::string& name : decisionNames)
    {
        std::cin >> name;
    }

    char marker = '\0';
    std::size_t defineNameCount = 0;
    std::cin >> marker >> defineNameCount;
    std::vector<std::string> defineNames(defineNameCount);
    for (std::string& name : defineNames)
    {
        std::cin >> name;
    }

    std::size_t lineCount = 0;
    std::cin >> lineCount;
    std::size_t decisions = 0;
    std::size_t leaks = 0;
    std::size_t misplacedDefines = 0;

    for (std::size_t lineNumber = 1; lineNumber <= lineCount; ++lineNumber)
    {
        std::string zone;
        std::cin >> zone;
        std::string text;
        std::getline(std::cin, text);

        const std::size_t comment = text.find("//");
        if (comment != std::string::npos)
        {
            text.erase(comment);
        }

        bool hasDecision = false;
        for (const std::string& name : decisionNames)
        {
            hasDecision = hasDecision || containsIdentifier(text, name);
        }
        bool hasDefine = false;
        for (const std::string& name : defineNames)
        {
            hasDefine = hasDefine || containsIdentifier(text, name);
        }

        const bool leak =
            hasDecision && (zone == "BOUCLE" || zone == "SCENE");
        const bool misplaced =
            hasDefine && zone != "FABRIQUE";
        if (zone == "INIT" && hasDecision)
        {
            ++decisions;
        }
        if (leak)
        {
            std::cout << "FUITE " << lineNumber << ' ' << zone << '\n';
            ++leaks;
        }
        if (misplaced)
        {
            std::cout << "DEFINI " << lineNumber << ' ' << zone << '\n';
            ++misplacedDefines;
        }
    }

    std::cout << "DECISIONS " << decisions << '\n';
    std::cout << "FUITES " << leaks << '\n';
    std::cout << "DEFINIS " << misplacedDefines << '\n';
    std::cout << "ABSTRACTION "
              << (leaks == 0 && misplacedDefines == 0 ? "TENUE" : "FUIT")
              << '\n';
    return 0;
}
