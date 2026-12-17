#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    double cx, cy, zp, W, H;
    double pxl, pyl;
    std::cin >> cx >> cy >> zp >> W >> H;
    std::cin >> pxl >> pyl;
    int r = 0;
    if (!(std::cin >> r)) r = 0;

    int touches = 0;
    for (int i = 1; i <= r; i++) {
        double ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;
        if (oz <= zp) {
            std::printf("%d DOS\n", i);
        } else if (dz == 0) {
            std::printf("%d PARALLELE\n", i);
        } else if (dz > 0) {
            std::printf("%d OPPOSE\n", i);
        } else {
            double t = (zp - oz) / dz;
            double x = ox + t * dx;
            double y = oy + t * dy;
            double u = (x - (cx - W / 2.0)) / W;
            double v = ((cy + H / 2.0) - y) / H;
            if (u < 0 || u >= 1 || v < 0 || v >= 1) {
                std::printf("%d HORS\n", i);
            } else {
                long long col = (long long)std::floor(u * pxl);
                long long lig = (long long)std::floor(v * pyl);
                touches++;
                std::printf("%d PIXEL %lld %lld\n", i, col, lig);
            }
        }
    }
    std::printf("TOUCHES %d SUR %d\n", touches, r);
    return 0;
}
