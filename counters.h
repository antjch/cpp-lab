
#pragma once

#include <string>

struct Counters {
    int default_ctor = 0;
    int value_ctor = 0;
    int copy_ctor = 0;
    int move_ctor = 0;
    int copy_assign = 0;
    int move_assign = 0;
    int dtor = 0;
};

Counters& global_counters();
void reset_counters();
void print_counters(const std::string& label);
