#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
[ $# -eq 1 ] || { echo "usage: $0 <day>"; exit 1; }
n=$(printf "%02d" "$((10#$1))")
d="days/day$n"
[ -e "$d" ] && { echo "$d already exists"; exit 1; }
mkdir -p "$d"
cp template/main.cpp "$d/main.cpp"
touch "$d/input.txt" "$d/example.txt"
cmake -B build -S . > /dev/null
echo "Created $d — build with: cmake --build build --target day$n && ./build/day$n"
