#include <cstdint>
#include <iostream>

int main()
{
    long long hz = 0;
    long long interpupillaryDistance = 0;
    std::size_t frameCount = 0;
    if (!(std::cin >> hz >> interpupillaryDistance >> frameCount))
    {
        return 0;
    }

    std::int64_t startX = 0;
    std::int64_t y = 0;
    std::int64_t z = 0;
    long long startYaw = 0;
    long long yawStep = 0;
    std::int64_t xStep = 0;
    std::cin >> startX >> y >> z >> startYaw >> yawStep >> xStep;

    const std::int64_t period =
        hz > 1 ? 1000000000LL / hz : 1000000000LL / 72;
    std::cout << "PERIODE " << period << '\n';

    const std::int64_t halfDistance = interpupillaryDistance / 2;
    for (std::size_t frame = 1; frame <= frameCount; ++frame)
    {
        const std::int64_t offset =
            static_cast<std::int64_t>(frame - 1);
        const std::int64_t headX = startX + offset * xStep;
        const long long rawYaw = startYaw + offset * yawStep;
        const int yaw = static_cast<int>((rawYaw % 4 + 4) % 4);

        std::int64_t rightX = 0;
        std::int64_t rightZ = 0;
        if (yaw == 0)
        {
            rightX = 1;
        }
        else if (yaw == 1)
        {
            rightZ = -1;
        }
        else if (yaw == 2)
        {
            rightX = -1;
        }
        else
        {
            rightZ = 1;
        }

        const std::int64_t leftX = headX - halfDistance * rightX;
        const std::int64_t leftZ = z - halfDistance * rightZ;
        const std::int64_t rightEyeX = headX + halfDistance * rightX;
        const std::int64_t rightEyeZ = z + halfDistance * rightZ;
        const std::int64_t instant =
            static_cast<std::int64_t>(frame) * period;

        std::cout << frame << " G " << leftX << ' ' << y << ' ' << leftZ
                  << " D " << rightEyeX << ' ' << y << ' ' << rightEyeZ
                  << " T " << instant << '\n';
    }
    return 0;
}
