#!/usr/bin/env bash
set -euo pipefail
g++ -std=c++20 -O0 -g -Wall -Wextra -Wpedantic -fno-elide-constructors *.cpp -o main
./main
