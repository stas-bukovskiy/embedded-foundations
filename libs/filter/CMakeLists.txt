# One module = one library + one test program.

# The library itself (what firmware will link against).
add_library(filter src/filter.c)
target_include_directories(filter PUBLIC include)   # others can #include "filter.h"
ef_strict_warnings(filter)
ef_sanitizers(filter)

# The unit-test program for this library (runs on your Mac/PC only).
add_executable(test_filter test/test_filter.c)
target_link_libraries(test_filter PRIVATE filter unity)
ef_strict_warnings(test_filter)
ef_sanitizers(test_filter)
add_test(NAME filter COMMAND test_filter)
