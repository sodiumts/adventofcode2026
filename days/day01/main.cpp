#include "aoc.hpp"
#include "day.hpp"

#include <cstdint>
#include <map>
#include <format>
#include <iostream>
#include <string_view>
#include <vector>
#include <ranges>
#include <algorithm>

namespace {

using Input = std::vector<std::string_view>;

std::uint64_t part1([[maybe_unused]] const Input& in) {
    auto nums = in | std::views::transform(aoc::ints) 
                   | std::views::transform([](const auto& e) { return e[0]; });

    std::map<uint16_t, uint16_t> numCounts;
    for (const auto &num: nums) numCounts[num]++;
    
    auto counts = numCounts | std::ranges::to<std::vector<std::pair<uint16_t, uint16_t>>>();

    std::ranges::sort(counts, std::greater{}, [](const auto& a){ return a.second; });

    auto res = counts | std::views::keys
                      | std::views::take(3);
    return std::ranges::fold_left(res, 1, std::multiplies<int>());
}

std::uint64_t part2([[maybe_unused]] const Input& in) {
    auto nums = in | std::views::transform(aoc::ints) 
                   | std::views::transform([](const auto& e) { return e[0]; });

    std::map<uint16_t, uint16_t> numCounts;
    for (const auto &num: nums) numCounts[num]++;
    
    auto counts = numCounts | std::ranges::to<std::vector<std::pair<uint16_t, uint16_t>>>();

    std::ranges::sort(counts, std::greater{}, [](const auto& a){ return a.second; });

    auto res = counts | std::views::keys
                      | std::views::reverse
                      | std::views::take(3);
    return std::ranges::fold_left(res, 1, std::multiplies<int>());
}

} // namespace

int main(int argc, char** argv) {
    const std::string text = aoc::read_input(argc, argv, day::dir);
    const Input in = aoc::lines(text);

    std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1(in), part2(in));
}
