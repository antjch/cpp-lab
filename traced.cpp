
#include "traced.h"
#include "counters.h"
#include <iostream>

int Traced::next_id_ = 1;

Traced::Traced() : value_(0), id_(next_id_++) {
    ++global_counters().default_ctor;
    std::cout << "Traced #" << id_ << " default-constructed\n";
}

Traced::Traced(int value) : value_(value), id_(next_id_++) {
    ++global_counters().value_ctor;
    std::cout << "Traced #" << id_ << " value-constructed (" << value_ << ")\n";
}

Traced::Traced(const Traced& other)
    : value_(other.value_), id_(next_id_++), moved_from_(false) {
    ++global_counters().copy_ctor;
    std::cout << "Traced #" << id_ << " copy-constructed from #" << other.id_ << "\n";
}

Traced::Traced(Traced&& other) noexcept
    : value_(other.value_), id_(next_id_++), moved_from_(false) {
    ++global_counters().move_ctor;
    other.value_ = -1;
    other.moved_from_ = true;
    std::cout << "Traced #" << id_ << " move-constructed from #" << other.id_ << "\n";
}

Traced& Traced::operator=(const Traced& other) {
    if (this != &other) {
        value_ = other.value_;
        moved_from_ = false;
        ++global_counters().copy_assign;
        std::cout << "Traced #" << id_ << " copy-assigned from #" << other.id_ << "\n";
    }
    return *this;
}

Traced& Traced::operator=(Traced&& other) noexcept {
    if (this != &other) {
        value_ = other.value_;
        moved_from_ = false;
        other.value_ = -1;
        other.moved_from_ = true;
        ++global_counters().move_assign;
        std::cout << "Traced #" << id_ << " move-assigned from #" << other.id_ << "\n";
    }
    return *this;
}

Traced::~Traced() {
    ++global_counters().dtor;
    std::cout << "Traced #" << id_ << " destroyed";
    if (moved_from_) std::cout << " (moved-from)";
    std::cout << "\n";
}

int Traced::value() const { return value_; }
int Traced::id() const { return id_; }
bool Traced::moved_from() const { return moved_from_; }
