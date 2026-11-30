#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

int main()
{
    std::size_t imageCount = 0;
    if (!(std::cin >> imageCount))
    {
        return 0;
    }

    if (imageCount == 0)
    {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    std::vector<std::int64_t> gpu(imageCount);
    std::vector<std::int64_t> cpu(imageCount);
    std::vector<std::int64_t> orders(imageCount);
    std::vector<std::int64_t> culled(imageCount);
    std::vector<std::int64_t> batches(imageCount);

    for (std::size_t i = 0; i < imageCount; ++i)
    {
        std::cin >> gpu[i] >> cpu[i] >> orders[i] >> culled[i] >> batches[i];
    }

    auto profile = [](std::vector<std::int64_t>& values)
    {
        std::sort(values.begin(), values.end());
        const std::int64_t median = values[values.size() / 2 - (values.size() % 2 == 0)];
        return std::pair<std::int64_t, std::int64_t>{
            median,
            values.back(),
        };
    };

    const auto gpuProfile = profile(gpu);
    const auto cpuProfile = profile(cpu);
    const auto orderProfile = profile(orders);
    const auto culledProfile = profile(culled);
    const auto batchProfile = profile(batches);

    std::cout << "GPU MEDIANE " << gpuProfile.first << " MAX " << gpuProfile.second << '\n';
    std::cout << "CPU MEDIANE " << cpuProfile.first << " MAX " << cpuProfile.second << '\n';
    std::cout << "ORDRES MEDIANE " << orderProfile.first << " MAX " << orderProfile.second << '\n';
    std::cout << "ELIMINES MEDIANE " << culledProfile.first << " MAX " << culledProfile.second << '\n';
    std::cout << "LOTS MEDIANE " << batchProfile.first << " MAX " << batchProfile.second << '\n';

    if (gpuProfile.first > cpuProfile.first)
        std::cout << "LIMITE CARTE\n";
    else if (cpuProfile.first > gpuProfile.first)
        std::cout << "LIMITE PROCESSEUR\n";
    else
        std::cout << "LIMITE EGALITE\n";
}
