#include "aoc.hpp"
#include "day.hpp"

#include <cstdint>
#include <format>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

using Input = std::vector<std::string_view>;

std::uint64_t part1([[maybe_unused]] const Input& in) {
    return 0;
}

std::uint64_t part2([[maybe_unused]] const Input& in) {
    return 0;
}

} // namespace

int main(int argc, char** argv) {
    const std::string text = aoc::read_input(argc, argv, day::dir);
    const Input in = aoc::lines(text);

    std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1(in), part2(in));
}
