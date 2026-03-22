
cpp_lab/

Purpose:
- small multi-file setup for focused experiments
- optimized for observation through console traces

Included topics:
- copy vs move construction
- copy vs move assignment
- pass-by-value
- const& vs &&
- return value optimization / copy elision
- vector growth and moves
- unique_ptr move semantics
- shared_ptr reference counting
- weak_ptr cycle breaking
- RAII cleanup on exceptions
- custom deleters
- scope guards

Files:
- main.cpp                 -> runs all experiments
- traced.h/.cpp            -> lifetime-tracing type with counters
- counters.h/.cpp          -> copy/move/destructor counters
- tracked_resource.h/.cpp  -> resource-owning type with logging
- scope_guard.h            -> tiny scope-exit helper
- macros.h                 -> tiny logging helpers
- run.sh                   -> normal debug-friendly build
- run_san.sh               -> sanitizer build
- run_no_elide.sh          -> disables copy elision for move/copy study

Typical loop:
1) edit main.cpp or supporting .h/.cpp files
2) ./run.sh
3) inspect output
