
#include <exception>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "counters.h"
#include "macros.h"
#include "scope_guard.h"
#include "traced.h"
#include "tracked_resource.h"

// ===== Language mechanics experiments =====

Traced make_traced() {
    Traced t(42);
    return t;
}

Traced pass_through(Traced t) {
    return t;
}

void take_by_value(Traced t) {
    LOG("inside take_by_value(), got object id=" << t.id() << " value=" << t.value());
}

void take_by_const_ref(const Traced& t) {
    LOG("inside take_by_const_ref(), got object id=" << t.id() << " value=" << t.value());
}

void take_by_rvalue_ref(Traced&& t) {
    LOG("inside take_by_rvalue_ref(), got object id=" << t.id() << " value=" << t.value());
}

void experiment_copy_vs_move() {
    TITLE("Experiment: copy ctor vs move ctor");
    reset_counters();

    Traced a(10);
    Traced b = a;
    Traced c = std::move(a);

    print_counters("copy vs move");
}

void experiment_copy_vs_move_assign() {
    TITLE("Experiment: copy assign vs move assign");
    reset_counters();

    Traced a(1);
    Traced b(2);
    Traced c(3);

    b = a;
    c = std::move(a);

    print_counters("assignments");
}

void experiment_pass_by_value() {
    TITLE("Experiment: pass by value");
    reset_counters();

    Traced a(5);
    take_by_value(a);
    take_by_value(std::move(a));

    print_counters("pass by value");
}

void experiment_refs() {
    TITLE("Experiment: const& vs && parameter");
    reset_counters();

    Traced a(7);
    take_by_const_ref(a);
    take_by_rvalue_ref(std::move(a));

    print_counters("refs");
}

void experiment_return_value_optimization() {
    TITLE("Experiment: return by value / copy elision");
    reset_counters();

    Traced x = make_traced();
    LOG("x.id() = " << x.id() << ", x.value() = " << x.value());

    print_counters("RVO / copy elision");
}

void experiment_pass_through() {
    TITLE("Experiment: pass-through function");
    reset_counters();

    Traced x(99);
    Traced y = pass_through(std::move(x));

    LOG("y.id() = " << y.id() << ", y.value() = " << y.value());
    print_counters("pass-through");
}

void experiment_vector_growth() {
    TITLE("Experiment: vector growth and moves");
    reset_counters();

    std::vector<Traced> v;
    v.reserve(2);

    v.emplace_back(1);
    v.emplace_back(2);
    v.emplace_back(3);

    print_counters("vector growth");
}

// ===== RAII / smart pointer experiments =====

void experiment_unique_ptr_move() {
    TITLE("Experiment: unique_ptr move semantics");

    auto p1 = std::make_unique<TrackedResource>("file-A");
    LOG("p1 is " << (p1 ? "non-null" : "null"));

    auto p2 = std::move(p1);
    LOG("after move, p1 is " << (p1 ? "non-null" : "null"));
    LOG("after move, p2 is " << (p2 ? "non-null" : "null"));
}

void experiment_shared_ptr_counts() {
    TITLE("Experiment: shared_ptr reference counting");

    auto p1 = std::make_shared<TrackedResource>("socket-B");
    LOG("count after p1 create = " << p1.use_count());

    {
        auto p2 = p1;
        LOG("count after p2 copy   = " << p1.use_count());

        {
            auto p3 = p2;
            LOG("count after p3 copy   = " << p1.use_count());
        }

        LOG("count after p3 dies    = " << p1.use_count());
    }

    LOG("count after p2 dies    = " << p1.use_count());
}

struct NodeStrong {
    std::string name;
    std::shared_ptr<NodeStrong> next;
    explicit NodeStrong(std::string n) : name(std::move(n)) {
        std::cout << "NodeStrong [" << name << "] created\n";
    }
    ~NodeStrong() {
        std::cout << "NodeStrong [" << name << "] destroyed\n";
    }
};

struct NodeWeak {
    std::string name;
    std::weak_ptr<NodeWeak> next;
    explicit NodeWeak(std::string n) : name(std::move(n)) {
        std::cout << "NodeWeak [" << name << "] created\n";
    }
    ~NodeWeak() {
        std::cout << "NodeWeak [" << name << "] destroyed\n";
    }
};

void experiment_shared_ptr_cycle_leak_demo() {
    TITLE("Experiment: shared_ptr cycle leak demo");

    auto a = std::make_shared<NodeStrong>("A");
    auto b = std::make_shared<NodeStrong>("B");

    a->next = b;
    b->next = a;

    LOG("A count = " << a.use_count());
    LOG("B count = " << b.use_count());
    LOG("Leaving scope: destructors will NOT run because of cycle");
}

void experiment_weak_ptr_break_cycle() {
    TITLE("Experiment: weak_ptr breaks cycle");

    auto a = std::make_shared<NodeWeak>("A");
    auto b = std::make_shared<NodeWeak>("B");

    a->next = b;
    b->next = a;

    LOG("A count = " << a.use_count());
    LOG("B count = " << b.use_count());
    LOG("Leaving scope: destructors SHOULD run because weak_ptr does not own");
}

void function_that_throws() {
    TrackedResource local("temp-C");
    throw std::runtime_error("boom");
}

void experiment_raii_exception_cleanup() {
    TITLE("Experiment: RAII cleanup on exception");

    try {
        function_that_throws();
    } catch (const std::exception& e) {
        LOG("caught exception: " << e.what());
    }
}

void experiment_custom_deleter() {
    TITLE("Experiment: unique_ptr custom deleter");

    auto deleter = [](TrackedResource* p) {
        std::cout << "Custom deleter running\n";
        delete p;
    };

    std::unique_ptr<TrackedResource, decltype(deleter)> p(
        new TrackedResource("custom-D"),
        deleter
    );
}

void experiment_scope_guard() {
    TITLE("Experiment: scope guard");

    bool cleaned = false;
    {
        auto guard = make_scope_guard([&]() {
            cleaned = true;
            std::cout << "scope guard cleanup executed\n";
        });

        LOG("inside scope");
    }
    LOG("cleaned = " << std::boolalpha << cleaned);
}

void experiment_vector_of_unique_ptr() {
    TITLE("Experiment: vector<unique_ptr<T>> ownership");

    std::vector<std::unique_ptr<TrackedResource>> v;
    v.push_back(std::make_unique<TrackedResource>("vec-1"));
    v.push_back(std::make_unique<TrackedResource>("vec-2"));

    auto moved_out = std::move(v[0]);
    LOG("v[0] after move is " << (v[0] ? "non-null" : "null"));
    LOG("moved_out is " << (moved_out ? "non-null" : "null"));
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    experiment_copy_vs_move();
    //experiment_copy_vs_move_assign();
    //experiment_pass_by_value();
    //experiment_refs();
    //experiment_return_value_optimization();
    //experiment_pass_through();
    //experiment_vector_growth();

    //experiment_unique_ptr_move();
    //experiment_shared_ptr_counts();
    //experiment_shared_ptr_cycle_leak_demo();
    //experiment_weak_ptr_break_cycle();
    //experiment_raii_exception_cleanup();
    //experiment_custom_deleter();
    //experiment_scope_guard();
    //experiment_vector_of_unique_ptr();

    return 0;
}
