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
    size_t z;

    Position(size_t x, size_t y, size_t z) : x(x), y(y), z(z)
    {
    }

    size_t distanceSquare(const Position& other) const
    {
        const auto dx = static_cast<std::int64_t>(other.x) - static_cast<std::int64_t>(x);

        const auto dy = static_cast<std::int64_t>(other.y) - static_cast<std::int64_t>(y);

        const auto dz = static_cast<std::int64_t>(other.z) - static_cast<std::int64_t>(z);

        return dx * dx + dy * dy + dz * dz;
    }
};

struct PairDistance
{
    size_t i;
    size_t j;

    size_t distSq;

    bool operator<(const PairDistance& other) const
    {
        // Compare by distSq, then i, then j
        return std::tie(distSq, i, j) < std::tie(other.distSq, other.i, other.j);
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
        return fmt::format_to(ctx.out(), "({}, {}, {})", p.x, p.y, p.z);
    }
};

template <>
struct fmt::formatter<PairDistance>
{
    constexpr auto parse(format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(const PairDistance& p, format_context& ctx) const
    {
        return fmt::format_to(ctx.out(), "({}, {})", p.i, p.j);
    }
};

std::vector<PairDistance> FindClosestKPairs(const std::vector<Position>& pts, size_t k)
{
    auto cmp = [](const PairDistance& a, const PairDistance& b) { return a.distSq < b.distSq; };
    std::priority_queue<PairDistance, std::vector<PairDistance>, decltype(cmp)> closest(cmp);

    size_t N = pts.size();

    for (size_t i = 0; i < N - 1; ++i)
    {
        for (size_t j = i + 1; j < N; ++j)
        {
            PairDistance pair {i, j, pts[i].distanceSquare(pts[j])};

            if (closest.size() < k)
            {
                closest.push(pair);
            }
            else if (pair < closest.top())
            {
                closest.pop();
                closest.push(pair);
            }
        }
    }

    std::vector<PairDistance> ret;
    ret.reserve(k);

    while (ret.size() < k)
    {
        ret.push_back(closest.top());
        closest.pop();
    }

    // Sine the top of the priority queue is the largest value, we need to reverse the vector
    // such that the closest pair is at the front
    std::reverse(ret.begin(), ret.end());

    return ret;
}

std::uint64_t SolvePartOne(std::istream& input, size_t k = 10)
{
    std::vector<Position> boxes;

    char comma = ',';
    size_t x, y, z;
    while (input >> x >> comma >> y >> comma >> z)
    {
        boxes.emplace_back(x, y, z);
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    const size_t N = boxes.size();

    // fmt::println("First five boxes: {}", boxes | std::views::take(5));

    std::vector<PairDistance> firstKPairs = FindClosestKPairs(boxes, k);

    // fmt::println("First five closest pairs: {}", firstKPairs | std::views::take(5));

    std::vector<size_t> heads(N);
    for (size_t i = 0; i < N; ++i)
    {
        heads[i] = i;
    }

    auto group = [&heads](size_t a, size_t b) mutable {
        // Find the head of a
        size_t headA = heads[a];
        size_t headB = heads[b];

        for (auto& head : heads)
        {
            if (head == headB)
            {
                head = headA;
            }
        }
    };

    for (const auto [i, j, _] : firstKPairs | std::views::take(k))
    {
        group(i, j);
    }

    // fmt::println("First five element's heads: {}", heads | std::views::take(5));
    // fmt::println("First five element's heads: {}", heads);

    std::vector<size_t> cnts(N, 0);
    for (const auto& head : heads)
    {
        ++cnts[head];
    }

    // We only care about the top three pairs
    std::partial_sort(cnts.begin(), cnts.begin() + 3, cnts.end(), std::greater<> {});

    return std::accumulate(cnts.begin(), cnts.begin() + 3, std::uint64_t {1}, std::multiplies<std::uint64_t> {});
}

struct DSU
{
    std::vector<size_t> parents;
    std::vector<size_t> sizes;
    size_t N;

    DSU(size_t n) : parents(n), sizes(n, 1), N(n)
    {
        std::iota(parents.begin(), parents.end(), 0);
    }

    size_t Find(size_t x)
    {
        if (parents[x] != x)
        {
            parents[x] = Find(parents[x]);
        }

        return parents[x];
    }

    bool Union(size_t a, size_t b)
    {
        a = Find(a);
        b = Find(b);

        if (a == b)
        {
            return false;
        }

        // Make sure the size of group A is larger than that of group B
        if (sizes[a] < sizes[b])
        {
            std::swap(a, b);
        }

        // Make group B a part of group A
        parents[b] = a;
        sizes[a] += sizes[b];

        --N;

        return true;
    }
};

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::vector<Position> boxes;

    char comma = ',';
    size_t x, y, z;
    while (input >> x >> comma >> y >> comma >> z)
    {
        boxes.emplace_back(x, y, z);
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    const size_t N = boxes.size();

    // We need all the pairs
    size_t k = N * (N - 1) / 2;
    std::vector<PairDistance> pairs = FindClosestKPairs(boxes, k);

    DSU dsu(N);

    for (const auto& [i, j, _] : pairs)
    {
        if (dsu.Union(i, j))
        {
            if (dsu.N == 1)
            {
                return static_cast<std::uint64_t>(boxes[i].x) * static_cast<std::uint64_t>(boxes[j].x);
            }
        }
    }

    return 0;
}

int main()
{
    const std::filesystem::path input_path = "day-8/input/day08.txt";
    std::ifstream file {input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    // clang-format off
    std::vector<std::string> testInput {
        "162,817,812",
        "57,618,57",
        "906,360,560",
        "592,479,940",
        "352,342,300",
        "466,668,158",
        "542,29,236",
        "431,825,988",
        "739,650,466",
        "52,470,668",
        "216,146,977",
        "819,987,18",
        "117,168,530",
        "805,96,715",
        "346,949,466",
        "970,615,88",
        "941,993,340",
        "862,61,35",
        "984,92,344",
        "425,690,689"
    };
    // clang-format on

    std::istringstream testCase(JoinLines(testInput));

    {
        TEST_EQ(SolvePartOne(testCase), 40, "Part One Test case #{}", 1);

        fmt::println("Ans one: {}", SolvePartOne(file, 1000));
    }

    file.clear();  // clears EOF state
    file.seekg(0); // returns to start of file

    testCase.clear();  // clears EOF state
    testCase.seekg(0); // returns to start of file

    {
        TEST_EQ(SolvePartTwo(testCase), 25272, "Part Two Test case #{}", 1);

        fmt::println("Ans one: {}", SolvePartTwo(file));
    }

    return 0;
}
