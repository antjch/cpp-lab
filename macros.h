
#pragma once
#include <iostream>

#define HR() std::cout << "----------------------------------------\n"
#define TITLE(name) do { HR(); std::cout << name << "\n"; HR(); } while (0)
#define LOG(msg) std::cout << msg << "\n"
