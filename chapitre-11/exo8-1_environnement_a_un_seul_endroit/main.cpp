#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace
{
long long readNumber(const std::string& text, bool& hasDigits)
{
    const char* begin = text.c_str();
    char* end = nullptr;
    const long long value = std::strtoll(begin, &end, 10);
    hasDigits = end != begin;
    return hasDigits ? value : 0;
}

bool readPose(const std::string& text, std::vector<long long>& pose)
{
    std::size_t position = 0;
    while (pose.size() < 5)
    {
        const std::string remaining = text.substr(position);
        bool hasDigits = false;
        const long long value = readNumber(remaining, hasDigits);
        if (!hasDigits)
        {
            return false;
        }
        pose.push_back(value);
        char* end = nullptr;
        std::strtoll(remaining.c_str(), &end, 10);
        position += static_cast<std::size_t>(end - remaining.c_str());
        while (position < text.size() &&
               (text[position] == ',' || text[position] == ' '))
        {
            ++position;
        }
    }
    return true;
}
}

int main()
{
    std::string codeLine;
    if (!std::getline(std::cin, codeLine))
    {
        return 0;
    }
    std::istringstream codeInput(codeLine);
    std::string backend;
    long long hz = 0;
    std::string halfRate;
    std::string depthLayer;
    std::string listExtensions;
    long long latency = 0;
    codeInput >> backend >> hz >> halfRate >> depthLayer >> listExtensions >>
        latency;

    std::string loader;
    std::getline(std::cin, loader);
    std::string poseLine;
    std::getline(std::cin, poseLine);
    std::vector<long long> pose;
    bool poseIsFixed = false;
    if (poseLine.compare(0, 6, "FIXE ") == 0)
    {
        std::vector<long long> initialPose;
        if (readPose(poseLine.substr(5), initialPose))
        {
            pose = initialPose;
            poseIsFixed = true;
        }
    }

    std::size_t variableCount = 0;
    std::cin >> variableCount;
    std::string line;
    std::getline(std::cin, line);

    std::size_t applied = 0;
    std::size_t ignored = 0;

    for (std::size_t i = 0; i < variableCount; ++i)
    {
        std::getline(std::cin, line);
        const std::size_t equals = line.find('=');
        if (equals == std::string::npos)
        {
            ++ignored;
            continue;
        }
        const std::string name = line.substr(0, equals);
        const std::string value = line.substr(equals + 1);
        bool recognized = true;

        if (name == "NK_XR_BACKEND")
        {
            if (value == "openxr")
            {
                backend = "OPENXR";
            }
            else
            {
                recognized = false;
            }
        }
        else if (name == "NK_XR_HZ" || name == "NK_XR_SIM_LATENCY_MS")
        {
            bool hasDigits = false;
            const long long number = readNumber(value, hasDigits);
            if (name == "NK_XR_HZ")
            {
                hz = number;
            }
            else
            {
                latency = number;
            }
        }
        else if (name == "NK_XR_HALF_RATE" ||
                 name == "NK_XR_DEPTH_LAYER" ||
                 name == "NK_XR_LIST_EXT")
        {
            if (value.empty())
            {
                recognized = false;
            }
            else
            {
                const bool enabled =
                    !(value == "false" || value[0] == '0');
                const std::string setting = enabled ? "OUI" : "NON";
                if (name == "NK_XR_HALF_RATE")
                {
                    halfRate = setting;
                }
                else if (name == "NK_XR_DEPTH_LAYER")
                {
                    depthLayer = setting;
                }
                else
                {
                    listExtensions = setting;
                }
            }
        }
        else if (name == "NK_XR_OPENXR_LOADER")
        {
            if (value.empty())
            {
                recognized = false;
            }
            else
            {
                loader = value;
            }
        }
        else if (name == "NK_XR_SIM_POSE")
        {
            std::vector<long long> candidate;
            if (readPose(value, candidate))
            {
                pose = candidate;
                poseIsFixed = true;
            }
            else
            {
                recognized = false;
            }
        }
        else
        {
            recognized = false;
        }

        if (recognized)
        {
            ++applied;
        }
        else
        {
            ++ignored;
        }
    }

    std::cout << "BACKEND " << backend << '\n';
    std::cout << "HZ " << hz << '\n';
    std::cout << "DEMI " << halfRate << '\n';
    std::cout << "PROFONDEUR " << depthLayer << '\n';
    std::cout << "LISTE " << listExtensions << '\n';
    std::cout << "LOADER " << loader << '\n';
    std::cout << "LATENCE " << latency << '\n';
    if (poseIsFixed)
    {
        std::cout << "POSE FIXE";
        for (long long value : pose)
        {
            std::cout << ' ' << value;
        }
        std::cout << '\n';
    }
    else
    {
        std::cout << "POSE LIBRE\n";
    }
    std::cout << "APPLIQUEES " << applied << '\n';
    std::cout << "IGNOREES " << ignored << '\n';
    return 0;
}
