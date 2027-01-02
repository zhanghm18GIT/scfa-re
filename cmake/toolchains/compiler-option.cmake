# scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
# Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
# Engine addition: https://github.com/Draiget/scfa-re/issues/1076

# What every start of the compiler gets, in CMake's own checks too. Each toolchain file names it behind the program.
#   --no-default-config: clang reads a file of options beside itself or in the user's folder, such as
#   ~/.config/clang/x86_64-unknown-linux-gnu.cfg. Its options would go into each command, and no command would show them:
#   one computer's simulation could round in another way (https://clang.llvm.org/docs/UsersManual.html#configuration-files).
# GUARDED(sim-parity): cmake/ScfaCheckSettings.cmake refuses a command without it, ScriptRules.NoStartOfTheCompilerReadsAFileOfOptions
# a start in our scripts.
set(SCFA_COMPILER_OPTION --no-default-config)

# CMake keeps what stood behind the compiler when a folder was made, so an older folder goes without until this, which
# stands behind project() (CMakeLists.txt). Our small tools may be built by another compiler, such as the GCC of GitHub's
# computers (scfa_small_tool): it reads no such file, and refuses the option.
macro(scfa_compiler_option_in_older_folders)
  foreach(_language IN ITEMS C CXX OBJC OBJCXX)
    if(CMAKE_${_language}_COMPILER_ID MATCHES "Clang" AND
       NOT "${CMAKE_${_language}_COMPILER_ARG1}" MATCHES "${SCFA_COMPILER_OPTION}")
      string(APPEND CMAKE_${_language}_COMPILER_ARG1 " ${SCFA_COMPILER_OPTION}")
    endif()
  endforeach()
endmacro()
