#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::size_t taskCount = 0;
    if (!(std::cin >> taskCount))
    {
        return 0;
    }

    if (taskCount == 0)
    {
        std::cout << "MONO 0\n";
        std::cout << "STEREO 0\n";
        std::cout << "RAPPORT AUCUN\n";
        std::cout << "NAIF 0\n";
        std::cout << "ECONOMIE 0\n";
        std::cout << "DOUBLENT AUCUN\n";
        return 0;
    }

    std::int64_t mono = 0;
    std::int64_t stereo = 0;
    std::int64_t naive = 0;
    std::vector<std::string> doubled;

    for (std::size_t i = 0; i < taskCount; ++i)
    {
        std::string name;
        std::int64_t cost = 0;
        char pointOfView = '\0';
        std::cin >> name >> cost >> pointOfView;

        mono += cost;
        naive += 2 * cost;
        if (pointOfView == 'V')
        {
            stereo += 2 * cost;
            doubled.push_back(name);
        }
        else
        {
            stereo += cost;
        }
    }

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    if (mono == 0)
        std::cout << "RAPPORT AUCUN\n";
    else
        std::cout << "RAPPORT " << stereo * 100 / mono << '\n';
    std::cout << "NAIF " << naive << '\n';
    std::cout << "ECONOMIE " << naive - stereo << '\n';
    std::cout << "DOUBLENT";
    if (doubled.empty())
    {
        std::cout << " AUCUN\n";
    }
    else
    {
        for (const std::string& name : doubled)
            std::cout << ' ' << name;
        std::cout << '\n';
    }
}
