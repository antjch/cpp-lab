
#include "tracked_resource.h"
#include <iostream>
#include <utility>

TrackedResource::TrackedResource(std::string name)
    : name_(std::move(name)), valid_(true) {
    std::cout << "Acquired resource [" << name_ << "]\n";
}

TrackedResource::~TrackedResource() {
    if (valid_) {
        std::cout << "Released resource [" << name_ << "]\n";
    } else {
        std::cout << "Destroyed moved-from resource shell\n";
    }
}

TrackedResource::TrackedResource(TrackedResource&& other) noexcept
    : name_(std::move(other.name_)), valid_(other.valid_) {
    other.valid_ = false;
    std::cout << "Moved resource ownership\n";
}

TrackedResource& TrackedResource::operator=(TrackedResource&& other) noexcept {
    if (this != &other) {
        name_ = std::move(other.name_);
        valid_ = other.valid_;
        other.valid_ = false;
        std::cout << "Move-assigned resource ownership\n";
    }
    return *this;
}

const std::string& TrackedResource::name() const { return name_; }
bool TrackedResource::valid() const { return valid_; }
