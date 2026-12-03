#include "aoc.hpp"
#include "day.hpp"

#include <algorithm>
#include <cstdint>
#include <format>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

using Input = std::vector<std::string_view>;

enum class Instructions {
    RED = 0,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET
};

auto parseInstructions(std::string_view instructionLine) -> std::vector<Instructions> {
    std::vector<Instructions> instructions;
    for (const auto &c: instructionLine) {
        if (c == 'r') instructions.push_back(Instructions::RED);
        else if (c == 'o') instructions.push_back(Instructions::ORANGE);
        else if (c == 'y') instructions.push_back(Instructions::YELLOW);
        else if (c == 'g') instructions.push_back(Instructions::GREEN);
        else if (c == 'b') instructions.push_back(Instructions::BLUE);
        else if (c == 'v') instructions.push_back(Instructions::VIOLET);
    }
    return instructions;
}


std::uint64_t part1([[maybe_unused]] const Input& in) {
    auto program = parseInstructions(in[0]);

    // r,o,y,g,b,v % 6
    // 0,1,2,3,4,5 % 6

    uint64_t rollCounter = 0;
    uint64_t currCounter = 0;
    for (const auto& instruction: program) {
        do {
            rollCounter = (rollCounter + 1) % 6;
            currCounter++;
        }
        while(rollCounter != static_cast<uint64_t>(instruction));
    }


    return currCounter;
}

std::uint64_t part2([[maybe_unused]] const Input& in) {
    auto program = parseInstructions(in[0]);

    // r,o,y,g,b,v % 6
    // 0,1,2,3,4,5 % 6

    uint64_t currCounter = 0;
    Instructions inst = Instructions::RED;
    while(!program.empty()) {
        const int ins = static_cast<int>(inst);
        for (int candidate = 0; candidate < 6; candidate++) {
            const int idx = ((ins - candidate) % 6 + 6) % 6; // I hate this
            const Instructions furthest = static_cast<Instructions>(idx);
            const auto it = std::find(program.begin(), program.end(), furthest);
            if (it != program.end()) {
                currCounter += 6 - candidate;
                inst = *it;
                program.erase(it);
                break;
            }
        }
    }

    return currCounter;
}

} // namespace

int main(int argc, char** argv) {
    const std::string text = aoc::read_input(argc, argv, day::dir);
    const Input in = aoc::lines(text);

    std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1(in), part2(in));
}
