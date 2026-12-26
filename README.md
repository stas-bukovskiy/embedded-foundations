# embedded-foundations

C and embedded foundations: small tested C modules and first STM32 / ESP32 projects.

## Layout

| Path | What it is |
| --- | --- |
| `CMakeLists.txt` | Root build file: global options + list of modules |
| `libs/<module>/include/` | Public header (`.h`) — the module's API |
| `libs/<module>/src/` | Implementation (`.c`) |
| `libs/<module>/test/` | Unit tests that run on your Mac/PC |
| `projects/` | Small firmware projects (STM32G474, ESP32-S3), one folder each |
| `cmake/` | Cross-compile toolchain files (Week 5) |
| `bare/` | Bare-metal Cortex-M programs (Week 5) |
| `third_party/unity/` | Unity test framework (git submodule) |
| `.github/workflows/ci.yml` | CI: build + tests on every push |

## Build and test

```bash
git clone --recursive <this repo>      # or: git submodule update --init
cmake -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

## Add a new module

1. Copy `libs/bits/` to `libs/<name>/` and rename files and targets.
2. Add `add_subdirectory(libs/<name>)` to the root `CMakeLists.txt`.
3. Build and test.
