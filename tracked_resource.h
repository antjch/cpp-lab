
#pragma once
#include <string>

class TrackedResource {
public:
    explicit TrackedResource(std::string name);
    ~TrackedResource();

    TrackedResource(const TrackedResource&) = delete;
    TrackedResource& operator=(const TrackedResource&) = delete;

    TrackedResource(TrackedResource&& other) noexcept;
    TrackedResource& operator=(TrackedResource&& other) noexcept;

    const std::string& name() const;
    bool valid() const;

private:
    std::string name_;
    bool valid_ = true;
};
