#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct SettingActions
{
    bool writes = false;
    bool environment = false;
    bool reads = false;
    bool getEnvironment = false;
};

int main()
{
    std::size_t actionCount = 0;
    if (!(std::cin >> actionCount))
    {
        return 0;
    }

    std::vector<std::string> order;
    std::map<std::string, SettingActions> settings;
    std::set<std::string> seen;
    for (std::size_t i = 0; i < actionCount; ++i)
    {
        std::string name;
        std::string action;
        std::cin >> name >> action;
        if (seen.insert(name).second)
        {
            order.push_back(name);
        }

        SettingActions& setting = settings[name];
        if (action == "ECRIT")
        {
            setting.writes = true;
        }
        else if (action == "ENV")
        {
            setting.environment = true;
        }
        else if (action == "LIT")
        {
            setting.reads = true;
        }
        else if (action == "GETENV")
        {
            setting.getEnvironment = true;
        }
    }

    std::size_t menuCount = 0;
    for (const std::string& name : order)
    {
        const SettingActions& actions = settings[name];
        std::string classification;
        if (actions.getEnvironment)
        {
            classification = "CACHE";
        }
        else if (!actions.reads)
        {
            classification = "FANTOME";
        }
        else if (!actions.writes && !actions.environment)
        {
            classification = "CONSTANTE";
        }
        else
        {
            classification = "MENU";
            ++menuCount;
        }
        std::cout << name << ' ' << classification << '\n';
    }
    std::cout << "MENU " << menuCount << " SUR " << order.size() << '\n';
    return 0;
}
