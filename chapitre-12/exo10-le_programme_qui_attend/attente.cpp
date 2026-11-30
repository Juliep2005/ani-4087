#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

std::int64_t median(std::vector<std::int64_t> values)
{
    std::sort(values.begin(), values.end());
    return values[values.size() / 2 - (values.size() % 2 == 0)];
}

int main()
{
    std::int64_t budget = 0;
    std::size_t seriesCount = 0;
    if (!(std::cin >> budget >> seriesCount))
    {
        return 0;
    }
    if (seriesCount == 0)
    {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (std::size_t series = 0; series < seriesCount; ++series)
    {
        std::string name;
        std::size_t measureCount = 0;
        std::cin >> name >> measureCount;

        std::vector<std::int64_t> gpu(measureCount);
        std::vector<std::int64_t> cpu(measureCount);
        std::vector<std::int64_t> interval(measureCount);
        for (std::size_t i = 0; i < measureCount; ++i)
            std::cin >> gpu[i] >> cpu[i] >> interval[i];

        const std::int64_t gpuMedian = median(gpu);
        const std::int64_t cpuMedian = median(cpu);
        const std::int64_t intervalMedian = median(interval);
        const std::int64_t cadence = 1000000 / intervalMedian;

        const bool gpuLarge = 2 * gpuMedian > budget;
        const bool cpuLarge = 2 * cpuMedian > budget;
        std::string verdict;
        if (gpuLarge && cpuLarge)
            verdict = "LES_DEUX";
        else if (gpuLarge)
            verdict = "CARTE";
        else if (cpuLarge)
            verdict = "PROCESSEUR";
        else if (intervalMedian > budget)
            verdict = "ATTENTE";
        else
            verdict = "DANS_LE_BUDGET";

        std::cout << name << " GPU " << gpuMedian
                  << " CPU " << cpuMedian
                  << " INTERVALLE " << intervalMedian
                  << " CADENCE " << cadence << ' ' << verdict << '\n';
    }
}
