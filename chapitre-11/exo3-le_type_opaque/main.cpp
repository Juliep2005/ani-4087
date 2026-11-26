#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct ProjectFile
{
    std::string name;
    std::vector<std::string> includes;
};

struct SearchNode
{
    std::string name;
    std::string path;
};

int main()
{
    std::size_t externalCount = 0;
    if (!(std::cin >> externalCount))
    {
        return 0;
    }

    std::set<std::string> externalHeaders;
    for (std::size_t i = 0; i < externalCount; ++i)
    {
        std::string name;
        std::cin >> name;
        externalHeaders.insert(name);
    }

    std::size_t fileCount = 0;
    std::cin >> fileCount;
    std::vector<ProjectFile> files(fileCount);
    std::unordered_map<std::string, std::size_t> fileIndex;
    for (std::size_t i = 0; i < fileCount; ++i)
    {
        std::size_t includeCount = 0;
        std::cin >> files[i].name >> includeCount;
        files[i].includes.resize(includeCount);
        for (std::string& include : files[i].includes)
        {
            std::cin >> include;
        }
        fileIndex[files[i].name] = i;
    }

    std::size_t unitCount = 0;
    for (const ProjectFile& file : files)
    {
        if (file.name.size() >= 4 &&
            file.name.compare(file.name.size() - 4, 4, ".cpp") == 0)
        {
            ++unitCount;
        }
    }

    if (unitCount == 0)
    {
        std::cout << "TOUCHEES 0 SUR 0\n";
        return 0;
    }

    std::size_t reachedCount = 0;
    for (const ProjectFile& unit : files)
    {
        if (unit.name.size() < 4 ||
            unit.name.compare(unit.name.size() - 4, 4, ".cpp") != 0)
        {
            continue;
        }

        std::queue<SearchNode> pending;
        std::set<std::string> visited;
        pending.push({unit.name, unit.name});
        visited.insert(unit.name);
        std::string externalPath;

        while (!pending.empty() && externalPath.empty())
        {
            SearchNode current = pending.front();
            pending.pop();
            const auto found = fileIndex.find(current.name);
            if (found == fileIndex.end())
            {
                if (externalHeaders.count(current.name) != 0)
                {
                    externalPath = current.path;
                }
                continue;
            }

            for (const std::string& include : files[found->second].includes)
            {
                if (visited.insert(include).second)
                {
                    pending.push({include, current.path + ">" + include});
                }
            }
        }

        if (externalPath.empty())
        {
            std::cout << unit.name << " NON\n";
        }
        else
        {
            ++reachedCount;
            std::cout << unit.name << " OUI " << externalPath << '\n';
        }
    }

    std::cout << "TOUCHEES " << reachedCount << " SUR " << unitCount << '\n';
    return 0;
}
