#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fmt/core.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>

int CalculateJoltageOne(std::string_view batteries)
{
    auto first = std::max_element(batteries.begin(), batteries.end() - 1);
    auto second = std::max_element(first + 1, batteries.end());

    return (*first - '0') * 10 + (*second - '0');
}

constexpr long long CalculateJoltageTwo(std::string_view batteries)
{
    constexpr int targetSz = 12;
    int removalCnt = batteries.size() - targetSz;
    std::string selected;
    selected.reserve(targetSz);

    for (char battery : batteries)
    {
        while (removalCnt > 0 && !selected.empty() && battery > selected.back())
        {
            selected.pop_back();
            --removalCnt;
        }

        selected.push_back(battery);
    }

    selected.resize(targetSz);

    long long ret = 0;
    for (const char digit : selected)
    {
        ret = ret * 10 + (digit - '0');
    }

    return ret;
}

static_assert(CalculateJoltageTwo("987654321111111") == 987654321111);
static_assert(CalculateJoltageTwo("811111111111119") == 811111111119);
static_assert(CalculateJoltageTwo("234234234234278") == 434234234278);
static_assert(CalculateJoltageTwo("818181911112111") == 888911112111);

int main(int argc, char* argv[])
{
    const std::filesystem::path input_path = "day-3/inputs/day03.txt";
    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'", input_path.string());
        return 1;
    }

    std::string line;
    long long totalJoltageOne = 0, totalJoltageTwo = 0;
    while (std::getline(file, line))
    {
        // fmt::println("Batteries: {}", line);
        totalJoltageOne += CalculateJoltageOne(line);
        totalJoltageTwo += CalculateJoltageTwo(line);
    }

    if (file.bad())
    {
        fmt::println(stderr, "Error: An I/O error occurred while reading the file.");
        return 1;
    }

    fmt::println("Ans 1: {}", totalJoltageOne);
    fmt::println("Ans 2: {}", totalJoltageTwo);

    return 0;
}
