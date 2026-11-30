#include <cstdint>
#include <iostream>
#include <vector>

struct View
{
    std::int64_t x;
    std::int64_t z;
    int quarterTurn;
};

struct Object
{
    std::int64_t x;
    std::int64_t z;
    std::int64_t halfX;
    std::int64_t halfZ;
};

static bool isOutsideAll(std::int64_t cameraX, std::int64_t cameraZ,
                         int quarterTurn, const Object& object,
                         std::int64_t field, bool forgottenPosition)
{
    std::int64_t xOffsets[2] = {
        forgottenPosition ? -object.halfX - cameraX
                          : object.x - object.halfX - cameraX,
        forgottenPosition ? object.halfX - cameraX
                          : object.x + object.halfX - cameraX,
    };
    std::int64_t zOffsets[2] = {
        forgottenPosition ? -object.halfZ - cameraZ
                          : object.z - object.halfZ - cameraZ,
        forgottenPosition ? object.halfZ - cameraZ
                          : object.z + object.halfZ - cameraZ,
    };

    bool rightAll = true;
    bool leftAll = true;
    bool backAll = true;
    for (int ix = 0; ix < 2; ++ix)
    {
        for (int iz = 0; iz < 2; ++iz)
        {
            std::int64_t dx = xOffsets[ix];
            std::int64_t dz = zOffsets[iz];
            std::int64_t x = 0;
            std::int64_t z = 0;
            if (quarterTurn == 0)
            {
                x = dx;
                z = dz;
            }
            else if (quarterTurn == 1)
            {
                x = dz;
                z = -dx;
            }
            else if (quarterTurn == 2)
            {
                x = -dx;
                z = -dz;
            }
            else
            {
                x = -dz;
                z = dx;
            }
            rightAll = rightAll && x + z > 0;
            leftAll = leftAll && z - x > 0;
            backAll = backAll && z < -field;
        }
    }
    return rightAll || leftAll || backAll;
}

int main()
{
    std::int64_t field = 0;
    std::size_t viewCount = 0;
    if (!(std::cin >> field >> viewCount))
    {
        return 0;
    }

    std::vector<View> views(viewCount);
    for (View& view : views)
        std::cin >> view.x >> view.z >> view.quarterTurn;

    std::size_t objectCount = 0;
    std::cin >> objectCount;
    std::vector<Object> objects(objectCount);
    for (Object& object : objects)
        std::cin >> object.x >> object.z >> object.halfX >> object.halfZ;

    if (viewCount == 0)
    {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    for (std::size_t i = 0; i < views.size(); ++i)
    {
        std::size_t justCulled = 0;
        std::size_t forgottenCulled = 0;
        for (const Object& object : objects)
        {
            if (isOutsideAll(views[i].x, views[i].z, views[i].quarterTurn,
                             object, field, false))
                ++justCulled;
            if (isOutsideAll(views[i].x, views[i].z, views[i].quarterTurn,
                             object, field, true))
                ++forgottenCulled;
        }
        std::cout << "VUE " << i + 1 << " JUSTE ELIMINES " << justCulled
                  << " DESSINES " << objectCount - justCulled << '\n';
        std::cout << "VUE " << i + 1 << " OUBLI ELIMINES " << forgottenCulled
                  << " DESSINES " << objectCount - forgottenCulled << '\n';
    }
}
