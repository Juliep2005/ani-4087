#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Post
{
    std::string name;
    std::int64_t measured;
};

int main()
{
    std::int64_t baseline = 0;
    std::size_t postCount = 0;
    if (!(std::cin >> baseline >> postCount))
    {
        return 0;
    }

    std::vector<Post> posts(postCount);
    for (std::size_t i = 0; i < postCount; ++i)
        std::cin >> posts[i].name >> posts[i].measured;

    std::stable_sort(posts.begin(), posts.end(),
                     [baseline](const Post& left, const Post& right)
                     {
                         return baseline - left.measured >
                                baseline - right.measured;
                     });

    std::int64_t total = 0;
    for (std::size_t i = 0; i < posts.size(); ++i)
    {
        const std::int64_t cost = baseline - posts[i].measured;
        total += cost;
        std::cout << i + 1 << ' ' << posts[i].name << ' ' << cost << '\n';
    }
    std::cout << "TOTAL " << total << '\n';
    std::cout << "RESTE " << baseline - total << '\n';
}
