#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main()
{
    std::int64_t eyeCount = 0;
    std::int64_t instanceMaximum = 0;
    std::int64_t orderCost = 0;
    std::size_t objectCount = 0;
    if (!(std::cin >> eyeCount >> instanceMaximum >> orderCost))
    {
        return 0;
    }
    std::cin >> objectCount;

    if (objectCount == 0)
    {
        std::cout << "AUCUN GROUPE\n";
        std::cout << "UN_PAR_UN 0 CPU 0\n";
        std::cout << "INSTANCIE 0 CPU 0\n";
        std::cout << "GAIN 0\n";
        return 0;
    }

    std::vector<std::pair<std::string, std::string>> objects(objectCount);
    std::vector<std::size_t> groupIds(objectCount);
    std::vector<std::pair<std::string, std::string>> groupKeys;
    std::map<std::pair<std::string, std::string>, std::size_t> groupForKey;

    for (std::size_t i = 0; i < objectCount; ++i)
    {
        std::cin >> objects[i].first >> objects[i].second;
        const auto key = objects[i];
        auto found = groupForKey.find(key);
        if (found == groupForKey.end())
        {
            found = groupForKey.emplace(key, groupKeys.size()).first;
            groupKeys.push_back(key);
        }
        groupIds[i] = found->second;
    }

    std::vector<std::size_t> counts(groupKeys.size(), 0);
    for (std::size_t i = 0; i < objectCount; ++i)
        ++counts[groupIds[i]];

    std::int64_t instancedOrders = 0;
    for (std::size_t i = 0; i < groupKeys.size(); ++i)
    {
        const std::int64_t packets =
            (static_cast<std::int64_t>(counts[i]) + instanceMaximum - 1)
            / instanceMaximum;
        instancedOrders += packets * eyeCount;
        std::cout << "GROUPE " << groupKeys[i].first << ' '
                  << groupKeys[i].second << ' '
                  << counts[i] << " ORDRES " << packets << '\n';
    }

    const std::int64_t oneByOne = eyeCount * static_cast<std::int64_t>(objectCount);
    const std::int64_t oneByOneCpu = oneByOne * orderCost;
    const std::int64_t instancedCpu = instancedOrders * orderCost;
    std::cout << "UN_PAR_UN " << oneByOne << " CPU " << oneByOneCpu << '\n';
    std::cout << "INSTANCIE " << instancedOrders << " CPU " << instancedCpu << '\n';
    std::cout << "GAIN " << oneByOneCpu - instancedCpu << '\n';
}
