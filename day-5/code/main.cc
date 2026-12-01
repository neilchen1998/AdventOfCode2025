#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <iostream>
#include <limits>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <vector>

using Interval = std::pair<long long, long long>;

bool CanMergeInclusive(const Interval& cur, const Interval& next)
{
    // (10, 20) and (12, 50)
    // this can be merged
    if (next.first <= cur.second)
    {
        return true;
    }

    // (10, 20) and (21, 50) can be merged
    // But (10, 20) and (22, 50) can not be merged
    if (cur.second < std::numeric_limits<long long>::max())
    {
        return next.first <= cur.second + 1;
    }

    return false;
}

std::vector<Interval> MergeInclusiveIntervals(std::vector<Interval> intervals)
{
    for (auto& [start, end] : intervals)
    {
        if (end < start)
        {
            std::swap(start, end);
        }
    }

    // Sort the ranges from small to large
    std::ranges::sort(intervals, [](const Interval& a, const Interval& b)
    {
        if (a.first != b.first)
        {
            return a.first < b.first;
        }

        return a.second < b.second;
    });

    std::vector<Interval> ret;
    ret.reserve(intervals.size());
    ret.push_back(intervals.front());

    for (size_t i = 1; i < intervals.size(); ++i)
    {
        auto& cur = ret.back();
        auto& next = intervals[i];

        // Check if we can merge the two ranges together
        // if so, then we grab the largest second value between the two
        // if not, then we just push back the next one
        if (CanMergeInclusive(cur, next))
        {
            cur.second = std::max(cur.second, next.second);
        }
        else
        {
            ret.push_back(next);
        }
    }

    return ret;
}

int main(int argc, char* argv[])
{
    const std::filesystem::path input_path = "day-5/inputs/day05.txt";
    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    bool queryPart = false;
    std::string line;
    std::vector<Interval> ranges;
    std::vector<long long> queries;
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            queryPart = true;
        }

        if (!queryPart)
        {
            std::istringstream iss(line);
            long long start, end;
            char dash;

            if (iss >> start >> dash >> end && dash == '-')
            {
                ranges.emplace_back(start, end);
            }
        }
        else
        {
            std::istringstream iss(line);
            long long query;
            if (iss >> query)
            {
                queries.emplace_back(query);
            }
        }
    }

    if (!file.eof())
    {
        fmt::println(stderr, "Error: Stopped early due to unexpected input format.");
        return 1;
    }

    long long freshCnt = 0;
    long long freshCntTwo = 0;

    std::vector<Interval> organizedRanges = MergeInclusiveIntervals(ranges);

    for (long long query : queries)
    {
        // Find the first interval such that the first element is strictly greater than the query
        auto upper = std::ranges::upper_bound(organizedRanges, query, std::ranges::less{}, &Interval::first);
        if (upper == organizedRanges.begin())
        {
            continue;
        }

        // We need to find the previous range and see if query is greater than the second element
        if (const auto& candidate = *std::prev(upper); query <= candidate.second)
        {
            ++freshCnt;
        }
    }

    for (const auto& [start, end] : organizedRanges)
    {
        freshCntTwo += (end - start + 1);
    }

    fmt::println("First five ranges :{}", ranges | std::ranges::views::take(5));
    fmt::println("First five queries: {}", std::span{queries}.first(5));

    fmt::println("Ans 1: {}", freshCnt);
    fmt::println("Ans 2: {}", freshCntTwo);

    return 0;
}
