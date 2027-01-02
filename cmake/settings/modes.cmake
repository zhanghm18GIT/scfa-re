# What a build is for, and the switches that follow from it. SCFA_MODE chooses one; the presets and `scfa` name
# the mode and no switch. A switch that somebody sets, as -DSCFA_THINLTO=OFF, wins over the mode.

# ---- The switches ----
# scfa_switch(<name> <variable of CMake> "<what for>"); the rows of the other files name them behind WHEN and UNLESS, so none is
# called like a value of a dimension. The first five have no variable, since they follow from others.

scfa_switch(OPTIMIZED "" "CMAKE_BUILD_TYPE is Release")
scfa_switch(AS_WRITTEN "" "CMAKE_BUILD_TYPE is Debug, whose code a debugger follows line by line")
scfa_switch(PROFILE_NAMES "" "PROFILE has a file, or PROFILE_COUNTS is on")
scfa_switch(PROFILE_OF_APPLE "" "the profile was recorded on macOS and is used on another system")
scfa_switch(STATIC_LIBC "" "SCFA_ANDROID_STATIC_EXECUTABLES (cmake/ScfaPosix.cmake) is on")
scfa_switch(WARNINGS SCFA_WARNINGS_AS_ERRORS "A warning of the compiler in the engine's own code, or of the linker, stops the build. OFF is for a compiler newer than those of the workflows, whose warnings nobody settled yet")
scfa_switch(PROFILE SCFA_PROFILE "Optimize for what recorded games ran, with the stored profile of the processor (cmake/pgo)")
scfa_switch(THINLTO SCFA_THINLTO "Optimize across files, in the linker (ThinLTO)")
scfa_switch(VTABLES SCFA_WHOLE_PROGRAM_VTABLES "With THINLTO: a virtual call with one target in the program is a direct one")
scfa_switch(LINKER_CACHE SCFA_LINKER_CACHE "Keep what ThinLTO compiled for the next link (cmake/ScfaLinkCache.cmake)")
scfa_switch(RELEASED SCFA_RELEASED "This game is for people to download: cmake/settings/released.cmake says what it has to have")
scfa_switch(TRACY SCFA_ENABLE_TRACY "Enable Tracy profiler instrumentation")
scfa_switch(PROFILE_COUNTS SCFA_PGO_GENERATE "Count what the code does, to record a profile")
scfa_switch(LINE_COUNTS SCFA_COVERAGE "Instrument every object for llvm-cov source-based coverage")
scfa_switch(ASAN SCFA_ASAN "Build with AddressSanitizer")
scfa_switch(TSAN SCFA_TSAN "Build with ThreadSanitizer")
scfa_switch(ORDER_CHECK SCFA_WORKER_ORDER_CHECK "The sim can run the pieces of its parallel phases in another order (sim_WorkerOrderCheck), to find one that depends on it")
scfa_switch(LINE_TABLES SCFA_LINE_TABLES_ONLY "Debug information that names files and lines, enough for a report, and no variables")
scfa_switch(CALL_HASH SCFA_CALL_HASH_BUILD "Instrument the build for tests/replay_sets (x86 headless only)")
scfa_switch(BOLT SCFA_BOLT_RELOCS "Linux: keep relocations in the linked binaries, the input llvm-bolt needs")

# ---- The modes ----
# scfa_mode(<value of MODE> <configuration of CMake> "<what for>" <switches>)

scfa_mode(RELEASE Release "a game for people to download" WARNINGS PROFILE THINLTO VTABLES RELEASED)
# RELEASE for the tests: some seventy programs hold the whole engine, and the cache compiles once what they have in common.
scfa_mode(SHIPPED Release "the tests, on the code that people download" WARNINGS PROFILE THINLTO VTABLES RELEASED LINKER_CACHE)
scfa_mode(PLAY Release "the game that you play on this computer" WARNINGS PROFILE THINLTO VTABLES LINKER_CACHE)
scfa_mode(PERF Release "looks where the time goes, in Tracy" WARNINGS THINLTO VTABLES TRACY)
# The one quick form: daily work, the tests and each pull request build it, so what one of them compiled serves the others.
# - Without THINLTO each of the many test programs takes the engine as it is compiled, and without PROFILE no change of a
#   profile compiles it again. The tests of the code that people download are SHIPPED.
# - It has the options of RELEASE for what the simulation computes, so a person may play it against others.
# - A warning stops it, as in a pull request. `scfa build dev -DSCFA_WARNINGS_AS_ERRORS=OFF` is for half an edit that
#   somebody only wants to see run.
# - LINE_TABLES: a crash and a profiler name files and lines. ORDER_CHECK costs a look at a number for each phase of the
#   simulation; only a stored profile does not go with it (src/moho/sim/SimWorkerOrder.h).
scfa_mode(DEV Release "optimized, and quick to build: daily work, tests, pull requests; the default" WARNINGS LINE_TABLES ORDER_CHECK)
scfa_mode(DEBUG Debug "one finds a fault with a debugger" WARNINGS)
# These look at the code as it is written: without a profile and ThinLTO.
scfa_mode(RECORD Release "records a profile" WARNINGS PROFILE_COUNTS)
scfa_mode(COVERAGE Release "which lines the tests reach" WARNINGS LINE_COUNTS)
scfa_mode(MEMORY RelWithDebInfo "stops at memory that is not the program's" WARNINGS ASAN LINE_TABLES ORDER_CHECK)
scfa_mode(RACES RelWithDebInfo "reports threads that touch the same memory without order" WARNINGS TSAN LINE_TABLES ORDER_CHECK)
