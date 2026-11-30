#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

int main()
{
    std::int64_t budget = 0;
    std::int64_t classWidth = 0;
    std::size_t imageCount = 0;
    if (!(std::cin >> budget >> classWidth >> imageCount))
    {
        return 0;
    }

    if (imageCount == 0)
    {
        std::cout << "MOYENNE 0\n";
        std::cout << "MEDIANE 0\n";
        std::cout << "MAX 0\n";
        std::cout << "HORS_BUDGET 0\n";
        std::cout << "POUR_MILLE 0\n";
        std::cout << "SERIE 0 DEBUT 1\n";
        return 0;
    }

    std::vector<std::int64_t> times(imageCount);
    std::int64_t sum = 0;
    for (std::size_t i = 0; i < imageCount; ++i)
    {
        std::cin >> times[i];
        sum += times[i];
    }

    std::vector<std::int64_t> sortedTimes = times;
    std::sort(sortedTimes.begin(), sortedTimes.end());
    const std::int64_t median =
        sortedTimes[sortedTimes.size() / 2 - (sortedTimes.size() % 2 == 0)];
    const std::int64_t maximum = sortedTimes.back();

    std::size_t overBudget = 0;
    for (const std::int64_t time : times)
    {
        if (time > budget)
            ++overBudget;
    }

    std::cout << "MOYENNE " << sum / static_cast<std::int64_t>(imageCount) << '\n';
    std::cout << "MEDIANE " << median << '\n';
    std::cout << "MAX " << maximum << '\n';
    std::cout << "HORS_BUDGET " << overBudget << '\n';
    std::cout << "POUR_MILLE "
              << static_cast<std::int64_t>(overBudget) * 1000
                     / static_cast<std::int64_t>(imageCount)
              << '\n';

    const std::int64_t firstClass =
        sortedTimes.front() / classWidth * classWidth;
    for (std::int64_t start = firstClass; start <= maximum; start += classWidth)
    {
        std::size_t count = 0;
        for (const std::int64_t time : times)
        {
            if (time >= start && time < start + classWidth)
                ++count;
        }
        std::cout << "HISTO " << start << ' ' << count << '\n';
    }

    std::size_t longest = 0;
    std::size_t longestStart = 1;
    std::size_t current = 0;
    std::size_t currentStart = 1;
    for (std::size_t i = 0; i < times.size(); ++i)
    {
        if (times[i] > budget)
        {
            if (current == 0)
                currentStart = i + 1;
            ++current;
            if (current > longest)
            {
                longest = current;
                longestStart = currentStart;
            }
        }
        else
        {
            current = 0;
        }
    }
    std::cout << "SERIE " << longest << " DEBUT " << longestStart << '\n';
}
