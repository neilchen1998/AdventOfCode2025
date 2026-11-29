#include <fmt/core.h>
#include <fstream>
#include <iostream>
#include <string_view>

int CalculatePartOne(char dir, int dist)
{
    static int pos = 50;
    static int zeroCnt = 0;

    pos += (dir == 'R') ? dist : -dist;
    pos = (pos % 100 + 100) % 100;

    zeroCnt += (pos == 0);

    return zeroCnt;
}

int CalculatePartTwo(char dir, int dist)
{
    static int pos = 50;
    static int zeroTouchCnt = 0;

    if (dir == 'R')
    {
        zeroTouchCnt += (pos + dist) / 100;
        pos = (pos + dist) % 100;
    }
    else if (dir == 'L')
    {
        if (pos == 0)
        {
            // When the position is at 0, it takes 100 ticks to reach position 0 again
            zeroTouchCnt += dist / 100;
        }
        else if (dist >= pos)
        {
            // We will be reaching position 0 at least once
            // and we need to calculate the remaining left rotation left
            zeroTouchCnt += 1;
            zeroTouchCnt += (dist - pos) / 100;
        }
        // else if (dist < pos)
        {
            // This is a trivial case since the dial will not cross position 0
            // due to insufficient amount of left rotations
        }

        pos = (pos - (dist % 100) + 100) % 100;
    }
    return zeroTouchCnt;
}

int main(int argc, char* argv[])
{
    const std::filesystem::path input_path = "day-1/inputs/day01.txt";
    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    char dir;
    int dist;
    int ans1, ans2;
    while (file >> dir >> dist)
    {
        // fmt::println("Dir: {}, Dist: {}", dir, dist);
        ans1 = CalculatePartOne(dir, dist);
        ans2 = CalculatePartTwo(dir, dist);
    }

    if (!file.eof())
    {
        fmt::println(stderr, "Error: Stopped early due to unexpected input format.");
        return 1;
    }

    fmt::println("Ans 1: {}", ans1);
    fmt::println("Ans 2: {}", ans2);

    return 0;
}
