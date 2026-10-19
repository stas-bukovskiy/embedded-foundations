# One module = one library + one test program.

# The library itself (what firmware will link against).
add_library(bits src/bits.c)
target_include_directories(bits PUBLIC include)   # others can #include "bits.h"
ef_strict_warnings(bits)
ef_sanitizers(bits)

# The unit-test program for this library (runs on your Mac/PC only).
add_executable(test_bits test/test_bits.c)
target_link_libraries(test_bits PRIVATE bits unity)
ef_strict_warnings(test_bits)
ef_sanitizers(test_bits)
add_test(NAME bits COMMAND test_bits)
