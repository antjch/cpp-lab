
#include "counters.h"
#include <iostream>

Counters& global_counters() {
    static Counters c;
    return c;
}

void reset_counters() {
    global_counters() = Counters{};
}

void print_counters(const std::string& label) {
    const Counters& c = global_counters();
    std::cout << "[Counters] " << label << "\n";
    std::cout << "  default_ctor: " << c.default_ctor << "\n";
    std::cout << "  value_ctor  : " << c.value_ctor << "\n";
    std::cout << "  copy_ctor   : " << c.copy_ctor << "\n";
    std::cout << "  move_ctor   : " << c.move_ctor << "\n";
    std::cout << "  copy_assign : " << c.copy_assign << "\n";
    std::cout << "  move_assign : " << c.move_assign << "\n";
    std::cout << "  dtor        : " << c.dtor << "\n";
}
