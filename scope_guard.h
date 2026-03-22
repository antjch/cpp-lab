
#pragma once
#include <utility>

template <class F>
class ScopeGuard {
public:
    explicit ScopeGuard(F f) : fn_(std::move(f)), active_(true) {}

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

    ScopeGuard(ScopeGuard&& other) noexcept
        : fn_(std::move(other.fn_)), active_(other.active_) {
        other.active_ = false;
    }

    ~ScopeGuard() {
        if (active_) fn_();
    }

    void dismiss() noexcept { active_ = false; }

private:
    F fn_;
    bool active_;
};

template <class F>
auto make_scope_guard(F f) {
    return ScopeGuard<F>(std::move(f));
}
