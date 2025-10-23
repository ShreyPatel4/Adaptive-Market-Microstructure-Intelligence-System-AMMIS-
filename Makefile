.PHONY: setup-debug setup-release setup-relwithdebinfo setup-asan build-debug build-release build-relwithdebinfo build-asan test bench clang-tidy cppcheck format

setup-debug:
conan install . --build=missing -s build_type=Debug --output-folder=build/debug

setup-release:
conan install . --build=missing -s build_type=Release --output-folder=build/release

setup-relwithdebinfo:
conan install . --build=missing -s build_type=RelWithDebInfo --output-folder=build/relwithdebinfo

setup-asan:
conan install . --build=missing -s build_type=Debug --output-folder=build/asan

build-debug:
cmake --preset debug
cmake --build --preset debug

build-release:
cmake --preset release
cmake --build --preset release

build-relwithdebinfo:
cmake --preset relwithdebinfo
cmake --build --preset relwithdebinfo

build-asan:
cmake --preset asan
cmake --build --preset asan

clang-tidy:
./scripts/run_clang_tidy.sh build/debug

cppcheck:
./scripts/run_cppcheck.sh build/debug

format:
find src include tests bench -type f \( -name '*.cpp' -o -name '*.hpp' \) -print0 | xargs -0 clang-format -i

bench:
cmake --build --preset relwithdebinfo --target latency_smoke
./build/relwithdebinfo/latency_smoke

test:
cmake --build --preset debug --target ammis_tests
ctest --preset debug
