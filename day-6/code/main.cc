#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstddef>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <numeric>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <vector>

long long ApplyOp(long long lhs, long long rhs, char op)
{
    switch (op)
    {
        case '+': return lhs + rhs;
        case '-': return lhs - rhs;
        case '*': return lhs * rhs;
        default:  return lhs;
    }
}

std::vector<long long> CalculateColumnWiseResult(const std::vector<std::vector<long long>>& inputs, const std::vector<char>& ops)
{
    std::vector<long long> colResult {inputs.front()};
    for (const std::vector<long long>& input : inputs | std::views::drop(1))
    {
        for (int i = 0; i < input.size(); ++i)
        {
            colResult[i] = ApplyOp(colResult[i], input[i], ops[i]);
        }
    }

    return colResult;
}

template <typename T>
T ParseColumn(std::string_view col)
{
    std::string digits;

    for (char c : col)
    {
        if (std::isdigit(c))
        {
            digits += c;
        }
    }

    T ret {};

    const auto [ptr, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), ret);

    return ret;
}

int main(int argc, char* argv[])
{
    const std::filesystem::path input_path = "day-6/input/day06.txt";
    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'\n", input_path.string());
        return 1;
    }

    {
        std::string line;
        std::vector<std::vector<long long>> inputs;
        std::vector<char> ops;
        bool opPart = false;
        while (std::getline(file, line))
        {
            std::istringstream iss(line);

            if (!opPart)
            {
                std::vector<long long> numbers;
                long long num;

                if (iss >> num)
                {
                    numbers.push_back(num);

                    while (iss >> num)
                    {
                        numbers.push_back(num);
                    }

                    inputs.push_back(numbers);
                }
                else
                {
                    opPart = true;
                }
            }

            if (opPart)
            {
                std::istringstream iss(line);   // re-captures the line again
                char op;

                while (iss >> op)
                {
                    ops.push_back(op);
                }
            }
        }

        std::vector<long long> colResult = CalculateColumnWiseResult(inputs, ops);

        fmt::println("First five inputs in the first line :{}", inputs.front() | std::ranges::views::take(5));
        fmt::println("First five operators: {}", std::span{ops}.first(5));

        fmt::println("Ans 1: {}", std::accumulate(colResult.begin(), colResult.end(), 0L));
    }

    // Reset
    file.clear();   // clear error flags
    file.seekg(0, std::ios::beg);   // moves to the beginning

    {
        // Part Two
        std::string line;
        std::vector<std::string> rawInputs;
        std::vector<long long> colResult;
        while (std::getline(file, line))
        {
            if (line.empty())
            {
                continue;
            }

            rawInputs.push_back(line);
        }

        std::vector<std::string> section;
        for (int i = rawInputs.front().size() - 1; i >= 0; --i)
        {
            std::string col;
            for (const auto& row : rawInputs)
            {
                col += row[i];
            }

            // Continue if this column does not contain any digits
            if (col.find_first_not_of(" \t\n\r\f\v") == std::string::npos)
            {
                continue;
            }

            section.push_back(col);

            if (col.back() == '+' || col.back() == '*')
            {
                long long sectionAns = ParseColumn<long long>(col.substr(0, col.length() - 1));
                char op = col.back();
                for (const std::string& num : section | std::views::take(section.size() - 1))   // gets rid of the last element
                {
                    long long val = ParseColumn<long long>(num);
                    sectionAns = ApplyOp(sectionAns, val, op);
                }

                colResult.push_back(sectionAns);

                section.clear();
            }
        }

        fmt::println("Ans 2: {}", std::accumulate(colResult.begin(), colResult.end(), 0LL));
    }

    return 0;
}
