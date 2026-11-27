#include <iostream>
#include <sstream>
#include <string>

namespace
{
void printFailure(std::size_t machine, const std::string& reason)
{
    std::cout << machine << " ECHEC " << reason << '\n';
}

bool isAbsolutePath(const std::string& path)
{
    return (!path.empty() && (path[0] == '\\' || path[0] == '/')) ||
           (path.size() >= 2 && path[1] == ':');
}

void removeCarriageReturn(std::string& line)
{
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
}
}

int main()
{
    std::size_t machineCount = 0;
    if (!(std::cin >> machineCount))
    {
        return 0;
    }
    std::string line;
    std::getline(std::cin, line);

    for (std::size_t machine = 1; machine <= machineCount; ++machine)
    {
        std::string manifestPath;
        std::getline(std::cin, manifestPath);
        removeCarriageReturn(manifestPath);

        std::getline(std::cin, line);
        removeCarriageReturn(line);
        std::istringstream lineInput(line);
        int manifestLineCount = 0;
        lineInput >> manifestLineCount;

        std::string manifest;
        for (int i = 0; i < manifestLineCount; ++i)
        {
            std::getline(std::cin, line);
            removeCarriageReturn(line);
            manifest += line;
            manifest += '\n';
        }

        if (manifestPath == "-")
        {
            std::cout << machine << " REGISTRE AUCUN\n";
            continue;
        }

        std::cout << machine << " MANIFESTE " << manifestPath << '\n';
        if (manifestLineCount == -1)
        {
            printFailure(machine, "ILLISIBLE");
            continue;
        }

        const std::string key = "\"library_path\"";
        const std::size_t keyPosition = manifest.find(key);
        if (keyPosition == std::string::npos)
        {
            printFailure(machine, "CLE");
            continue;
        }

        const std::size_t colon = manifest.find(':', keyPosition + key.size());
        if (colon == std::string::npos)
        {
            printFailure(machine, "DEUX_POINTS");
            continue;
        }

        const std::size_t firstQuote = manifest.find('"', colon + 1);
        if (firstQuote == std::string::npos)
        {
            printFailure(machine, "GUILLEMET");
            continue;
        }
        const std::size_t secondQuote = manifest.find('"', firstQuote + 1);
        if (secondQuote == std::string::npos)
        {
            printFailure(machine, "GUILLEMET");
            continue;
        }

        std::string value;
        for (std::size_t i = firstQuote + 1; i < secondQuote; ++i)
        {
            if (manifest[i] == '\\' && i + 1 < secondQuote &&
                manifest[i + 1] == '\\')
            {
                value += '\\';
                ++i;
            }
            else
            {
                value += manifest[i];
            }
        }

        if (value.empty())
        {
            printFailure(machine, "VIDE");
            continue;
        }

        const bool absolute = isAbsolutePath(value);
        std::cout << machine << " VALEUR " << value << '\n';
        std::cout << machine << (absolute ? " ABSOLU\n" : " RELATIF\n");

        std::string loadedPath = value;
        if (!absolute)
        {
            const std::size_t separator =
                manifestPath.find_last_of("\\/");
            if (separator != std::string::npos)
            {
                loadedPath = manifestPath.substr(0, separator + 1) + value;
            }
        }
        std::cout << machine << " CHARGE " << loadedPath << '\n';
    }
    return 0;
}
