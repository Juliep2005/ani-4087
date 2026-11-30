#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::string kind;
    std::int64_t recommendedWidth = 0;
    std::int64_t recommendedHeight = 0;
    if (!(std::cin >> kind >> recommendedWidth >> recommendedHeight))
    {
        return 0;
    }

    if (kind == "SIM")
        recommendedWidth /= 2;

    std::int64_t fixedCost = 0;
    std::int64_t variableCost = 0;
    std::int64_t budget = 0;
    std::size_t scaleCount = 0;
    std::cin >> fixedCost >> variableCost >> budget >> scaleCount;

    std::cout << "RECOMMANDE " << recommendedWidth << ' '
              << recommendedHeight << '\n';

    std::int64_t bestScale = -1;
    for (std::size_t i = 0; i < scaleCount; ++i)
    {
        std::int64_t scale = 0;
        std::cin >> scale;
        if (scale < 20)
            scale = 20;
        if (scale > 200)
            scale = 200;

        std::int64_t width = recommendedWidth * scale / 100;
        std::int64_t height = recommendedHeight * scale / 100;
        if (width < 64)
            width = 64;
        if (height < 64)
            height = 64;

        const std::int64_t pixels = width * height;
        const std::int64_t gpu =
            fixedCost + variableCost * pixels / 1000000;
        const char* verdict = gpu <= budget ? "OK" : "TROP";
        std::cout << scale << ' ' << width << ' ' << height << ' '
                  << pixels << ' ' << gpu << ' ' << verdict << '\n';
        if (gpu <= budget && scale > bestScale)
            bestScale = scale;
    }

    if (bestScale < 0)
        std::cout << "MEILLEURE AUCUNE\n";
    else
        std::cout << "MEILLEURE " << bestScale << '\n';
}
