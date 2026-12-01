#include <array>
#include <cstddef>
#include <filesystem>
#include <fmt/core.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr std::array<int, 8> dr {1,  1,  0, -1, -1, -1, 0, 1};
constexpr std::array<int, 8> dc {0, -1, -1, -1,  0,  1, 1, 1};

long FindNumberOfAccesses(const std::vector<std::vector<char>>& map)
{
    const size_t M = map.size();
    const size_t N = map.front().size();
    long ret = 0;

    for (int i = 0; i < M; ++i)
    {
        for (int j = 0; j < N; ++j)
        {
            if (map[i][j] != '@')
            {
                continue;
            }

            int adjCnt = 0;
            for (int dir = 0; dir < 8; ++dir)
            {
                int u = i + dr[dir], v = j + dc[dir];
                if (u >= 0 && u < M && v >= 0 && v < N && map[u][v] == '@')
                {
                    ++adjCnt;
                }
            }

            ret += (adjCnt < 4);
        }
    }

    return ret;
}

std::vector<std::pair<int, int>> helper(const std::vector<std::vector<char>>& map)
{
    const size_t M = map.size();
    const size_t N = map.front().size();
    std::vector<std::pair<int, int>> ret;

    for (int i = 0; i < M; ++i)
    {
        for (int j = 0; j < N; ++j)
        {
            if (map[i][j] != '@')
            {
                continue;
            }

            int adjCnt = 0;
            for (int dir = 0; dir < 8; ++dir)
            {
                int u = i + dr[dir], v = j + dc[dir];
                if (u >= 0 && u < M && v >= 0 && v < N && map[u][v] == '@')
                {
                    ++adjCnt;
                }
            }

            if (adjCnt < 4)
            {
                ret.emplace_back(i, j);
            }
        }
    }

    return ret;
}

long long FindNumberOfRemovals(std::vector<std::vector<char>> map)
{
    long long ret = 0;

    while (true)
    {
        auto removals = helper(map);

        if (removals.empty())
        {
            return ret;
        }

        ret += removals.size();

        for (const auto& [x, y] : removals)
        {
            map[x][y] = 'x';
        }
    }

    return ret;
}

int main(int argc, char* argv[])
{
    const std::filesystem::path input_path = "day-4/inputs/day04.txt";
    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'", input_path.string());
        return 1;
    }

    std::vector<std::vector<char>> map;
    std::string line;
    while (std::getline(file, line))
    {
        // fmt::println("Row: {}", line);
        std::vector<char> row;
        for (const char c : line)
        {
            row.push_back(c);
        }
        map.push_back(row);
    }

    long long ans1 = FindNumberOfAccesses(map);
    long long ans2 = FindNumberOfRemovals(map);

    if (file.bad())
    {
        fmt::println(stderr, "Error: An I/O error occurred while reading the file.");
        return 1;
    }

    fmt::println("Ans 1: {}", ans1);
    fmt::println("Ans 2: {}", ans2);

    return 0;
}
