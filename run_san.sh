#!/usr/bin/env bash
set -euo pipefail
g++ -std=c++20 -O0 -g -Wall -Wextra -Wpedantic -fsanitize=address,undefined -fno-omit-frame-pointer *.cpp -o main
./main
