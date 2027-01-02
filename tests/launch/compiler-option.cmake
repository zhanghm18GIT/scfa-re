# A file of options that lies on a computer changes no build: cmake/toolchains/compiler-option.cmake. The compiler of this
# build says what it would do (-###), with a planted file that makes its arithmetic another one. ctest runs it as
# `compiler_option`:
#
#   cmake -DCOMPILER=<clang or clang-cl> -DWORK=<a folder of its own> -P tests/launch/compiler-option.cmake
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/ScfaPolicy.cmake" NO_POLICY_SCOPE)
include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/toolchains/compiler-option.cmake")

file(WRITE "${WORK}/a.c" "int a;\n")
foreach(name IN ITEMS clang clang-cl) # as the driver is called: clang++ has one of its own
  file(WRITE "${WORK}/${name}.cfg" "-Xclang -ffp-contract=fast\n")
endforeach()

# Sets <out> to what the compiler would start with the options <ARGN>.
function(would_start out)
  execute_process(COMMAND "${COMPILER}" ${ARGN} "--config-user-dir=${WORK}" "-###" -c a.c
    WORKING_DIRECTORY "${WORK}" RESULT_VARIABLE status OUTPUT_VARIABLE said ERROR_VARIABLE said)
  if(NOT status EQUAL 0 OR NOT said MATCHES "-cc1")
    message(FATAL_ERROR "The compiler does not say what it would start (${status}):\n${said}")
  endif()
  set(${out} "${said}" PARENT_SCOPE)
endfunction()

would_start(without)
if(NOT without MATCHES "-ffp-contract=fast")
  message(FATAL_ERROR "The planted file is not read, so this shows nothing:\n${without}")
endif()
would_start(with ${SCFA_COMPILER_OPTION})
if(with MATCHES "-ffp-contract=fast" OR with MATCHES "Configuration file:")
  message(FATAL_ERROR "${SCFA_COMPILER_OPTION} does not keep a file of options out:\n${with}")
endif()

# An older folder gets the option once, and a compiler that is not clang never, as it would refuse it.
foreach(id IN ITEMS Clang AppleClang GNU MSVC)
  set(CMAKE_C_COMPILER cc)
  set(CMAKE_C_COMPILER_ID ${id})
  set(CMAKE_C_COMPILER_ARG1 "")
  scfa_compiler_option_in_older_folders()
  scfa_compiler_option_in_older_folders()
  string(STRIP "${CMAKE_C_COMPILER_ARG1}" given)
  string(COMPARE EQUAL "${given}" "${SCFA_COMPILER_OPTION}" has)
  if((id MATCHES "Clang" AND NOT has) OR (NOT id MATCHES "Clang" AND NOT given STREQUAL ""))
    message(FATAL_ERROR "A folder of an older build with the compiler ${id} got \"${given}\"")
  endif()
endforeach()
message(STATUS "No file of options gets into a compile")
