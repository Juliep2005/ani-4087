#include <iostream>
#include <string>

int main()
{
    std::size_t machineCount = 0;
    if (!(std::cin >> machineCount))
    {
        return 0;
    }
    if (machineCount == 0)
    {
        std::cout << "AUCUNE MACHINE\n";
        return 0;
    }

    for (std::size_t machine = 1; machine <= machineCount; ++machine)
    {
        std::string requestedBackend;
        std::string variable;
        std::string loader;
        std::string registry;
        std::string binding;
        std::string graphics;
        std::cin >> requestedBackend >> variable >> loader >> registry >>
            binding >> graphics;

        const auto emit = [machine](const std::string& message)
        {
            std::cout << machine << ' ' << message << '\n';
        };

        std::size_t loadedCount = 0;
        std::size_t releasedCount = 0;
        bool openXrReady = false;
        bool variableOccupiedFirstSlot = false;
        std::string source;

        if (requestedBackend == "SIMULATEUR")
        {
            emit("BACKEND SIMULATEUR DEMANDE");
        }
        else
        {
            if (variable != "-")
            {
                variableOccupiedFirstSlot = variable != "ABSENT";
                if (variable == "ABSENT")
                {
                    emit("VARIABLE IGNOREE");
                }
                else
                {
                    emit("VARIABLE CHARGEE");
                    ++loadedCount;
                    if (variable == "BON")
                    {
                        openXrReady = true;
                        source = "VARIABLE";
                    }
                    else
                    {
                        emit("SANS_ENTREE");
                        ++releasedCount;
                    }
                }
            }

            if (!openXrReady && !variableOccupiedFirstSlot)
            {
                if (loader == "ABSENT")
                {
                    emit("LOADER ABSENT");
                }
                else if (loader != "-")
                {
                    emit("LOADER CHARGE");
                    ++loadedCount;
                    if (loader == "BON")
                    {
                        openXrReady = true;
                        source = "LOADER";
                    }
                    else
                    {
                        emit("SANS_ENTREE");
                        ++releasedCount;
                    }
                }
            }

            if (!openXrReady && registry != "-")
            {
                emit("DIRECT " + registry);
                if (registry == "BON")
                {
                    ++loadedCount;
                    openXrReady = true;
                    source = "DIRECT";
                }
                else if (registry == "NEGO_KO")
                {
                    ++loadedCount;
                    ++releasedCount;
                }
            }

            if (openXrReady)
            {
                emit("BACKEND OPENXR " + source);
                if (binding == "NON")
                {
                    emit("LIAISON ECHOUEE");
                    ++releasedCount;
                    openXrReady = false;
                }
            }
            else
            {
                emit("BACKEND INDISPONIBLE");
            }
        }

        if (openXrReady)
        {
            emit("NIVEAU 1 CASQUE");
        }
        else if (graphics == "OUI")
        {
            emit("NIVEAU 2 SIMULATEUR CARTE");
        }
        else
        {
            emit("NIVEAU 3 SIMULATEUR LOGICIEL");
        }
        emit("CHARGEES " + std::to_string(loadedCount) + " LIBEREES " +
             std::to_string(releasedCount));
    }
    return 0;
}
