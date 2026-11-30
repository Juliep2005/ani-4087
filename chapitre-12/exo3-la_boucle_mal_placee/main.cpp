#include <cstdint>
#include <iostream>
#include <string>

int main()
{
    std::int64_t velocity = 0;
    std::int64_t deltaMilliseconds = 0;
    std::int64_t frameCount = 0;
    if (!(std::cin >> velocity >> deltaMilliseconds >> frameCount))
    {
        return 0;
    }

    std::size_t loopCount = 0;
    std::cin >> loopCount;

    const std::int64_t expected =
        frameCount * velocity * deltaMilliseconds;
    std::cout << "ATTENDUE " << expected << '\n';

    std::size_t falseCount = 0;
    for (std::size_t i = 1; i <= loopCount; ++i)
    {
        std::int64_t eyes = 0;
        std::string location;
        std::int64_t divider = 0;
        std::cin >> eyes >> location >> divider;

        const std::int64_t updates =
            location == "DEHORS" ? 1 : eyes;
        const std::int64_t position =
            frameCount * updates * velocity * deltaMilliseconds / divider;

        const char* verdict = updates == divider
                                  ? "JUSTE"
                                  : (updates > divider ? "TROP_VITE" : "TROP_LENT");
        if (updates != divider)
            ++falseCount;

        std::cout << i << " MAJ " << updates << " POSITION " << position
                  << " VERDICT " << verdict << '\n';
    }

    std::cout << "FAUSSES " << falseCount << '\n';
}
