#include <iostream>
#include <set>
#include <string>
#include <vector>

int main()
{
    std::size_t countA = 0;
    if (!(std::cin >> countA))
    {
        return 0;
    }
    std::vector<std::string> listA(countA);
    std::set<std::string> setA;
    for (std::string& name : listA)
    {
        std::cin >> name;
        setA.insert(name);
    }

    std::size_t countB = 0;
    std::cin >> countB;
    std::vector<std::string> listB(countB);
    std::set<std::string> setB;
    for (std::string& name : listB)
    {
        std::cin >> name;
        setB.insert(name);
    }

    std::size_t common = 0;
    for (const std::string& name : setA)
    {
        if (setB.count(name) != 0)
        {
            ++common;
        }
    }
    std::cout << "DEUX " << common << '\n';

    std::size_t differences = 0;
    std::set<std::string> printedA;
    for (const std::string& name : listA)
    {
        if (setB.count(name) == 0 && printedA.insert(name).second)
        {
            std::cout << "SEUL_A " << name << '\n';
            ++differences;
        }
    }
    std::set<std::string> printedB;
    for (const std::string& name : listB)
    {
        if (setA.count(name) == 0 && printedB.insert(name).second)
        {
            std::cout << "SEUL_B " << name << '\n';
            ++differences;
        }
    }

    std::set<std::string> united = setA;
    united.insert(setB.begin(), setB.end());
    std::cout << "DIFFERENTES " << differences << " SUR "
              << united.size() << '\n';
    return 0;
}
