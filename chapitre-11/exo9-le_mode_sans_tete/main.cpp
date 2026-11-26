#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    long long hz = 0;
    std::string poseMode;
    if (!(std::cin >> hz >> poseMode))
    {
        return 0;
    }

    long long pose[5] = {0, 0, 0, 1700, 0};
    if (poseMode == "FIXE")
    {
        for (long long& value : pose)
        {
            std::cin >> value;
        }
    }

    std::size_t frameCount = 0;
    std::cin >> frameCount;
    std::vector<std::int64_t> runA(frameCount);
    std::vector<std::int64_t> runB(frameCount);
    for (std::int64_t& time : runA)
    {
        std::cin >> time;
    }
    for (std::int64_t& time : runB)
    {
        std::cin >> time;
    }

    const std::int64_t period =
        hz > 0 ? 1000000000LL / hz : 0;
    std::cout << "PERIODE " << period << '\n';
    std::cout << "POSE";
    for (long long value : pose)
    {
        std::cout << ' ' << value;
    }
    std::cout << '\n';

    std::int64_t firstRawDifference = 0;
    std::int64_t firstRelativeDifference = 0;
    for (std::size_t i = 0; i < frameCount; ++i)
    {
        const std::int64_t raw = runB[i] - runA[i];
        const std::int64_t relative =
            (runB[i] - runB[0]) - (runA[i] - runA[0]);
        const std::int64_t scripted =
            static_cast<std::int64_t>(i + 1) * period;
        std::cout << i + 1 << " BRUT " << raw << " RELATIF " << relative
                  << " SCRIPTE " << scripted << '\n';
        if (raw != 0 && firstRawDifference == 0)
        {
            firstRawDifference = static_cast<std::int64_t>(i + 1);
        }
        if (relative != 0 && firstRelativeDifference == 0)
        {
            firstRelativeDifference = static_cast<std::int64_t>(i + 1);
        }
    }

    if (firstRawDifference == 0)
    {
        std::cout << "BRUT IDENTIQUE\n";
    }
    else
    {
        std::cout << "BRUT DIFFERENT " << firstRawDifference << '\n';
    }
    if (firstRelativeDifference == 0)
    {
        std::cout << "RELATIF IDENTIQUE\n";
    }
    else
    {
        std::cout << "RELATIF DIFFERENT " << firstRelativeDifference << '\n';
    }
    return 0;
}
