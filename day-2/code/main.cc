#include <cstddef>
#include <filesystem>
#include <fmt/core.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

bool IsInvalidOne(long long number)
{
    std::string str(std::to_string(number));
    std::size_t len = str.length();
    int half = len / 2;

    // If a number has an odd number of digit
    // This number does NOT contain repetitive pattern
    if (len % 2)
    {
        return false;
    }

    // Splice the number into two halves and compare them
    return (str.substr(half) == str.substr(0, half));
}

bool IsInvalidTwo(long long number)
{
    // The oldest trick in the book
    // If you want to check if a pattern exists, then create a new string that is consist of the original string twice
    // then search for the original string in it
    // Let say an invalid string is ABCABC, then the new string will be ABCABCABCABC
    // You can find that "ABCABC" appears in "BCABCABCAB"
    std::string str(std::to_string(number));
    std::string doubled = str + str;
    std::string_view inner(doubled.data() + 1, doubled.size() - 2);

    return (inner.find(str) != std::string_view::npos);
}

int main(int argc, char* argv[])
{
    const std::filesystem::path input_path = "day-2/inputs/day02.txt";
    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    std::string range;
    long long ans1 = 0, ans2 = 0;

    while (std::getline(file, range, ','))
    {
        std::stringstream rangeStream(range);

        long long first, second;
        char dash;

        if (rangeStream >> first >> dash >> second && dash == '-')
        {
            // fmt::println("First: {}, second: {}", first, second);

            for (long long i = first; i <= second; ++i)
            {
                ans1 += (IsInvalidOne(i)) ? i : 0;
                ans2 += (IsInvalidTwo(i)) ? i : 0;
            }
        }
        else
        {
            fmt::println(stderr, "Error: Invalid range '{}'", range);
            return 1;
        }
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
