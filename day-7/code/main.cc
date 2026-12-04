#include <algorithm>
#include <array>
#include <cassert>
#include <compare>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "common/io/io.hpp"
#include "common/test/test.hpp"

std::uint64_t SolvePartOne(std::istream& input)
{
    std::uint64_t ret = 0;
    std::vector<std::string> map;

    std::string line;
    while (std::getline(input, line))
    {
        line.erase(std::remove(line.begin(), line.end(), '\0'), line.end()); // removes the null terminator at the end
        map.push_back(line);
    }

    // fmt::println("Map (first five lines): {}", map | std::views::take(5));

    size_t startPos = map.front().find('S');

    // fmt::println("Tachyon starts at: {}", startPos);

    std::unordered_set<size_t> curPositions {startPos};

    for (const std::string& row : map | std::views::drop(1))
    {
        std::unordered_set<size_t> nextPositions {curPositions};
        for (size_t i = 0; i < row.length(); ++i)
        {
            // Check if there are both a splitter and a ray of tachyon
            if (row[i] == '^' && curPositions.find(i) != curPositions.end())
            {
                // Make sure the left tachyon is within bound
                if (size_t left = i - 1; left < row.length())
                {
                    nextPositions.insert(left);
                }

                // Make sure the right tachyon is within bound
                if (size_t right = i + 1; right < row.length())
                {
                    nextPositions.insert(right);
                }

                ++ret;

                // Remove the ray of tachyon
                nextPositions.erase(i);
            }
        }

        curPositions = nextPositions;

        // fmt::println("Row: {}", curPositions);
    }

    return ret;
}

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::vector<std::string> map;

    std::string line;
    while (std::getline(input, line))
    {
        line.erase(std::remove(line.begin(), line.end(), '\0'),
                   line.end()); // removes the null terminator at the end
        map.push_back(line);
    }

    size_t startPos = map.front().find('S');

    // fmt::println("Tachyon starts at: {}", startPos);

    std::vector<std::uint64_t> curTimeline(map.front().length(), 0);
    curTimeline[startPos] = 1;

    for (const std::string& row : map | std::views::drop(1))
    {
        std::vector<std::uint64_t> nextTimeline(map.front().length(), 0);

        for (size_t i = 0; i < row.length(); ++i)
        {
            // Check if there is at least one ray and a splitter
            if (curTimeline[i] > 0 && row[i] == '^')
            {
                // Make sure the left ray is within bound
                if (i > 0)
                {
                    nextTimeline[i - 1] += curTimeline[i];
                }

                // Make sure the right ray is within bound
                if (size_t right = i + 1; right < row.length())
                {
                    nextTimeline[right] += curTimeline[i];
                }
            }
            else if (curTimeline[i] > 0)
            {
                // There is no splitters but there is at least one ray
                // those rays just move to the next timeline
                nextTimeline[i] += curTimeline[i];
            }
        }

        std::swap(curTimeline, nextTimeline);
    }

    // Return the sum of all rays from all elements in the current timeline
    return std::accumulate(curTimeline.begin(), curTimeline.end(), std::uint64_t {0});
}

int main()
{
    const std::filesystem::path input_path = "day-7/input/day07.txt";
    std::ifstream file {input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    // clang-format off
    std::vector<std::string> testInput {
        ".......S.......",
        "...............",
        ".......^.......",
        "...............",
        "......^.^......",
        "...............",
        ".....^.^.^.....",
        "...............",
        "....^.^...^....",
        "...............",
        "...^.^...^.^...",
        "...............",
        "..^...^.....^..",
        "...............",
        ".^.^.^.^.^...^.",
        "..............."
    };
    // clang-format on

    std::istringstream testCase(JoinLines(testInput));

    {
        TEST_EQ(SolvePartOne(testCase), 21, "Part One Test case #{}", 1);

        fmt::println("Ans one: {}", SolvePartOne(file));
    }

    file.clear();  // clears EOF state
    file.seekg(0); // returns to start of file

    testCase.clear();  // clears EOF state
    testCase.seekg(0); // returns to start of file

    {
        TEST_EQ(SolvePartTwo(testCase), 40, "Part Two Test case #{}", 1);

        fmt::println("Ans one: {}", SolvePartTwo(file));
    }

    return 0;
}
