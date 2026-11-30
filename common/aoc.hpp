#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace aoc {

[[nodiscard]] std::string read_input(int argc, char** argv, std::string_view day_dir);

[[nodiscard]] std::vector<std::string_view> lines(std::string_view text);
std::vector<std::string_view> lines(std::string&&) = delete;

[[nodiscard]] std::vector<std::string_view> split(std::string_view text, std::string_view delim);
std::vector<std::string_view> split(std::string&&, std::string_view) = delete;

[[nodiscard]] std::vector<std::int64_t> ints(std::string_view text);

} // namespace aoc
