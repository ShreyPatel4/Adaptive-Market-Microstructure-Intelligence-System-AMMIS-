# AMMIS Build and Infrastructure Skeleton

This repository provides a reproducible C++20 workspace for latency-focused research and development.
It bundles build system tooling, dependency management, automated testing, benchmarking, logging,
and metrics so that developers can iterate quickly and confidently.

## Repository Layout

```
cmake/            # Shared CMake modules and project options
scripts/          # Helper scripts for static analysis and tooling
src/              # Library and application sources
include/          # Public headers
bench/            # Google Benchmark suites
tests/            # GoogleTest unit tests
proto/            # Placeholder for protobuf definitions
third_party/      # Placeholder for vendored code
docker/           # Container images for local simulation
data/             # Sample and fixture data (placeholder)
```

## Prerequisites

- [Conan 2](https://conan.io)
- CMake 3.21+
- Ninja
- A modern C++20 compiler (GCC 11+/Clang 13+)
- `clang-tidy`, `clang-format`, and `cppcheck`

The provided [`docker/Dockerfile`](docker/Dockerfile) installs a compatible toolchain for local use.

## Quickstart

1. **Install dependencies with Conan**

   ```bash
   conan profile detect --force
   make setup-debug
   make setup-relwithdebinfo
   ```

2. **Configure and build**

   ```bash
   make build-debug        # Debug build with tests and tooling
   make build-relwithdebinfo  # Optimized build with LTO enabled
   ```

3. **Run the unit tests**

   ```bash
   make test
   ```

4. **Run the latency benchmark**

   ```bash
   make bench
   ```

5. **Boot the metrics-enabled entrypoint**

   ```bash
   cmake --build --preset relwithdebinfo --target ammis_app
   ./build/relwithdebinfo/ammis_app &
   curl http://localhost:9464/metrics
   ```

   The application keeps the HTTP server alive for five seconds to allow scraping.

## Tooling Presets

`CMakePresets.json` defines several build configurations:

- `debug`: Debug build with full warnings and compile commands.
- `release`: Optimized build with IPO/LTO enabled.
- `relwithdebinfo`: Optimized build with symbols and IPO.
- `asan`: Debug build with AddressSanitizer and UndefinedBehaviorSanitizer.

Optional Profile-Guided Optimization hooks can be toggled via
`AMMIS_ENABLE_PGO_GENERATE` and `AMMIS_ENABLE_PGO_USE` cache variables.

## Static Analysis and Formatting

- **clang-tidy**: `make clang-tidy`
- **cppcheck**: `make cppcheck`
- **clang-format**: `make format`

These commands operate on the debug build directory and require a prior `make build-debug` run.

## Continuous Integration

GitHub Actions (`.github/workflows/ci.yml`) builds the project on Ubuntu for both GCC and
Clang, runs the test suite, and executes `cppcheck` and `clang-tidy`. Conan packages are
cached between runs to minimize cold-start time.

## Docker Usage

Build the development container and mount your workspace:

```bash
docker build -t ammis-dev -f docker/Dockerfile .
docker run --rm -it -v "$(pwd)":/workspace ammis-dev
```

From inside the container, follow the quickstart instructions above.
