#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Configuration
{
    std::string name;
    std::int64_t debit;
};

int main()
{
    std::size_t count = 0;
    if (!(std::cin >> count))
    {
        return 0;
    }
    if (count == 0)
    {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    std::vector<Configuration> configurations(count);
    for (Configuration& configuration : configurations)
    {
        std::int64_t width = 0;
        std::int64_t height = 0;
        std::int64_t images = 0;
        std::int64_t hertz = 0;
        std::cin >> configuration.name >> width >> height >> images >> hertz;
        configuration.debit = width * height * images * hertz;
        std::cout << configuration.name << " DEBIT " << configuration.debit << '\n';
    }

    const std::int64_t firstDebit = configurations.front().debit;
    for (const Configuration& configuration : configurations)
    {
        const std::int64_t ratio =
            firstDebit == 0 ? 0 : configuration.debit * 100 / firstDebit;
        std::cout << "RAPPORT " << configuration.name << ' ' << ratio << '\n';
    }

    std::size_t mostDemanding = 0;
    for (std::size_t i = 1; i < configurations.size(); ++i)
    {
        if (configurations[i].debit > configurations[mostDemanding].debit)
            mostDemanding = i;
    }
    std::cout << "PLUS_GOURMAND " << configurations[mostDemanding].name << '\n';
}
