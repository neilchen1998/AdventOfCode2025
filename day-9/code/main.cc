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
#include <iterator>
#include <numeric>
#include <optional>
#include <queue>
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

struct Position
{
    size_t x;
    size_t y;

    Position(size_t x, size_t y) : x(x), y(y)
    {
    }

    size_t distanceSquare(const Position& other) const
    {
        const auto dx = static_cast<std::int64_t>(other.x) - static_cast<std::int64_t>(x);

        const auto dy = static_cast<std::int64_t>(other.y) - static_cast<std::int64_t>(y);

        return dx * dx + dy * dy;
    }
};

template <>
struct fmt::formatter<Position>
{
    constexpr auto parse(format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(const Position& p, format_context& ctx) const
    {
        return fmt::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};

uint64_t FindRectangleArea(const Position& a, const Position& b)
{
    std::size_t deltaX = (a.x > b.x) ? (a.x - b.x) : (b.x - a.x);
    std::size_t deltaY = (a.y > b.y) ? (a.y - b.y) : (b.y - a.y);

    return (deltaX + 1) * (deltaY + 1);
}

std::vector<Position> GetAllPositions(std::istream& input)
{
    std::vector<Position> pts;
    char comma = ',';
    size_t x, y;
    while (input >> y >> comma >> x)
    {
        pts.emplace_back(x, y);
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    return pts;
}

std::uint64_t SolvePartOne(std::istream& input)
{
    std::uint64_t ret = 0;

    std::vector<Position> pts = GetAllPositions(input);

    // fmt::println("First five points: {}", pts | std::views::take(5));

    const size_t N = pts.size();

    for (size_t i = 0; i < (N - 1); ++i)
    {
        for (size_t j = i + 1; j < N; ++j)
        {
            uint64_t curVal = FindRectangleArea(pts[i], pts[j]);

            ret = std::max(curVal, ret);
        }
    }

    return ret;
}

std::pair<std::vector<size_t>, std::vector<size_t>> CoordinateCompression(const std::vector<Position>& pts)
{
    std::unordered_set<size_t> xs;
    std::unordered_set<size_t> ys;

    for (const auto& [x, y] : pts)
    {
        xs.insert(x);
        xs.insert(x + 1);
        ys.insert(y);
        ys.insert(y + 1);
    }

    std::vector<size_t> retXs {xs.begin(), xs.end()};
    std::vector<size_t> retYs {ys.begin(), ys.end()};

    std::sort(retXs.begin(), retXs.end());
    std::sort(retYs.begin(), retYs.end());

    return {retXs, retYs};
}

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::uint64_t ret = 0;

    std::vector<Position> pts = GetAllPositions(input);

    auto [xs, ys] = CoordinateCompression(pts);

    const size_t N = pts.size();

    for (size_t i = 0; i < (N - 1); ++i)
    {
        for (size_t j = i + 1; j < N; ++j)
        {
            uint64_t curVal = FindRectangleArea(pts[i], pts[j]);

            ret = std::max(curVal, ret);
        }
    }

    return ret;
}

int main()
{
    const std::filesystem::path input_path = "day-9/input/day09.txt";
    std::ifstream file {input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    std::vector<std::string> testInput {"7,1", "11,1", "11,7", "9,7", "9,5", "2,5", "2,3", "7,3"};

    std::istringstream testCase(JoinLines(testInput));

    {
        TEST_EQ(SolvePartOne(testCase), 50, "Part One Test case #{}", 1);

        fmt::println("Ans one: {}", SolvePartOne(file));
    }

    file.clear();  // clears EOF state
    file.seekg(0); // returns to start of file

    testCase.clear();  // clears EOF state
    testCase.seekg(0); // returns to start of file

    {
        TEST_EQ(SolvePartTwo(testCase), 24, "Part Two Test case #{}", 1);

        fmt::println("Ans two: {}", SolvePartTwo(file));
    }

    return 0;
}
