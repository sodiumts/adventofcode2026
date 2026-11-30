#include "aoc.hpp"

#include <cctype>
#include <charconv>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <ranges>
#include <span>
#include <stdexcept>

namespace fs = std::filesystem;

namespace aoc {

std::string read_input(int argc, char** argv, std::string_view day_dir) {
    const std::span args(argv, static_cast<std::size_t>(argc));
    const fs::path dir{day_dir};

    fs::path path = dir / "input.txt";
    if (args.size() > 1) {
        const fs::path arg{args[1]};
        path = (arg.is_relative() && !fs::exists(arg) && fs::exists(dir / arg)) ? dir / arg : arg;
    }

    std::ifstream in{path, std::ios::binary};
    if (!in) throw std::runtime_error(std::format("cannot open input: {}", path.string()));
    return {std::istreambuf_iterator<char>{in}, {}};
}

std::vector<std::string_view> lines(std::string_view text) {
    if (text.ends_with('\n')) text.remove_suffix(1);
    if (text.empty()) return {};

    std::vector<std::string_view> out;
    for (auto part : text | std::views::split('\n')) {
        std::string_view line{part.begin(), part.end()};
        if (line.ends_with('\r')) line.remove_suffix(1);
        out.push_back(line);
    }
    return out;
}

std::vector<std::string_view> split(std::string_view text, std::string_view delim) {
    if (delim.empty()) return {text};
    std::vector<std::string_view> out;
    for (auto part : text | std::views::split(delim))
        out.emplace_back(part.begin(), part.end());
    return out;
}

std::vector<std::int64_t> ints(std::string_view text) {
    const auto is_digit = [](char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; };

    std::vector<std::int64_t> out;
    const char* p = text.data();
    const char* const end = p + text.size();
    while (p < end) {
        const bool starts_number = is_digit(*p) || (*p == '-' && p + 1 < end && is_digit(p[1]));
        if (!starts_number) { ++p; continue; }

        std::int64_t value{};
        const auto [next, ec] = std::from_chars(p, end, value);
        if (ec == std::errc::result_out_of_range)
            throw std::out_of_range(std::format("integer too large: {}", std::string_view{p, next}));
        out.push_back(value);
        p = next;
    }
    return out;
}

} // namespace aoc
