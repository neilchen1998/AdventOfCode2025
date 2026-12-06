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
    while (input >> x >> comma >> y)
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

bool IsInsidePolygon(const std::vector<Position>& vertices, const Position& p)
{
    bool isInside = false;

    const size_t N = vertices.size();

    // Loop through the entire vertices by grabbing two vertices
    for (size_t i = 0; i < N; ++i)
    {
        Position v1 = vertices[i];
        Position v2 = vertices[(i + 1) % N];

        // Check if the point is on a vertical boundary (between two vertices)
        // and the y position of the point is within the two vertices
        if (v1.x == v2.x && p.x == v1.x && p.y >= std::min(v1.y, v2.y) && p.y <= std::max(v1.y, v2.y))
        {
            return true;
        }

        // Check if the point is on a vehorizontalrtical boundary
        // and the x position of the point is within the two vertices
        if (v1.y == v2.y && p.y == v1.y && p.x >= std::min(v1.x, v2.x) && p.x <= std::max(v1.x, v2.x))
        {
            return true;
        }

        // We use ray casting method to determine if a point is outside or insider the polygon
        // by drawing a horizontal line and see how many time this ray crosses the vertices (a vertical line does the job as well)
        // if the ray crosses the vertices an even number of times, that means the point is not within the polygon
        // (the ray enters in and exits the polygon)
        // However, if the ray enters the polygon but never goes out, that means the point is within the polygon
        if (v1.x == v2.x && p.x < v1.x && p.y >= std::min(v1.y, v2.y) && p.y < std::max(v1.y, v2.y))
        {
            // Flip the boolean flag
            isInside = !isInside;
        }
    }

    return isInside;
}

bool IsValidRectangle(const std::vector<Position>& vertices, const Position& a, const Position& b)
{
    const auto [minX, maxX] = std::minmax(a.x, b.x);
    const auto [minY, maxY] = std::minmax(a.y, b.y);

    // Construct the four vertices in CCW
    const std::array<Position, 4> corners {Position {minX, minY}, Position {minX, maxY}, Position {maxX, maxY}, Position {maxX, minY}};

    // Those four vertices need all to be within the polygon
    for (const Position& corner : corners)
    {
        if (!IsInsidePolygon(vertices, corner))
        {
            return false;
        }
    }

    const size_t N = vertices.size();

    // Check if any vertex of the polygon cross the interior of the rectangle
    // if so, then this rectangle is invalid
    for (size_t i = 0; i < N; ++i)
    {
        Position v1 = vertices[i];
        Position v2 = vertices[(i + 1) % N];

        // Check if a vertical polygon edge crosses the interior of the rectangle
        if (v1.x == v2.x && v1.x > minX && v1.x < maxX && minY < std::max(v1.y, v2.y) && maxY > std::min(v1.y, v2.y))
        {
            return false;
        }

        // Check if a horizontal polygon edge crosses the interior of the rectangle
        if (v1.y == v2.y && v1.y > minY && v1.y < maxY && minX < std::max(v1.x, v2.x) && maxX > std::min(v1.x, v2.x))
        {
            return false;
        }
    }

    return true;
}

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::uint64_t ret = 0;

    std::vector<Position> pts = GetAllPositions(input);

    const size_t N = pts.size();

    for (size_t i = 0; i < N; i++)
    {
        for (size_t j = i + 1; j < N; j++)
        {
            uint64_t area = FindRectangleArea(pts[i], pts[j]);

            // Check if the supposed area is larger than the current before checking its validity
            if (area > ret && IsValidRectangle(pts, pts[i], pts[j]))
            {
                ret = area;
            }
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
