# CplusAsan

<one-line description>

## Requirements

- CMake ≥ 3.20
- C++17-capable compiler (GCC ≥ 7, Clang ≥ 5, MSVC ≥ 19.14)
- Optional but recommended: GDB or LLDB for debugging; VSCode + the recommended extensions for the best experience.

## Build

```bash
cmake -S . -B build
cmake --build build -j
```

Default build type is `RelWithDebInfo` — optimized but keeps debug info, so crashes still produce usable stack traces. For a true release build:

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release -j
```

## Run

```bash
./build/CplusAsan
```

不带参数会打印可用示例列表。当前项目内置了多个 sanitizer 示例：

```bash
./build/CplusAsan heap-overflow-write
./build/CplusAsan use-after-free
./build/CplusAsan memory-leak
./build/CplusAsan data-race
```

## Sanitizer 示例

项目提供 `ENABLE_ASAN`、`ENABLE_TSAN`、`ENABLE_UBSAN` 三个 CMake 开关，用于演示不同类别的运行时错误检测。

### AddressSanitizer（内存错误）

```bash
cmake -S . -B build-asan -DENABLE_ASAN=ON
cmake --build build-asan -j

./build-asan/CplusAsan heap-overflow-write   # heap-buffer-overflow
./build-asan/CplusAsan heap-overflow-read    # heap-buffer-overflow on read
./build-asan/CplusAsan use-after-free        # heap-use-after-free
./build-asan/CplusAsan double-free           # attempting double-free
./build-asan/CplusAsan stack-overflow        # stack-buffer-overflow
./build-asan/CplusAsan global-overflow       # global-buffer-overflow
./build-asan/CplusAsan memory-leak           # memory leak（Linux 支持，macOS 默认不支持）
```

ASan 会在访问越界或非法内存时立即报错，很多时候比真正“踩坏”别人的内存还要早，因此即使程序没有崩溃也能定位问题。

### ThreadSanitizer（线程竞争）

ASan 不能检测多线程 data race；需要用 TSan：

```bash
cmake -S . -B build-tsan -DENABLE_TSAN=ON
cmake --build build-tsan -j

./build-tsan/CplusAsan data-race
```

注意：**ASan 与 TSan 不能同时启用**，CMake 会报错阻止。

### 批量运行并生成报告

项目提供 [run_sanitizer_demos.sh](run_sanitizer_demos.sh)，一次性跑完所有 ASan / TSan 示例，并在 `reports/` 目录生成带时间戳的 Markdown 报告：

```bash
./run_sanitizer_demos.sh
```

运行前需要已经构建好 `build-asan` 和 `build-tsan`（脚本会自动检查）。

### UndefinedBehaviorSanitizer（未定义行为）

```bash
cmake -S . -B build-ubsan -DENABLE_UBSAN=ON
cmake --build build-ubsan -j
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

Test files live under `tests/` with the `Test*.cpp` naming pattern — `tests/CMakeLists.txt` auto-discovers them via `gtest_discover_tests`, so adding a new test is just `tests/TestMyModule.cpp`.

## Debug

Open the folder in VSCode (`code .`). The project ships launch configurations (`.vscode/launch.json`):

- **(gdb) Launch CplusAsan** / **(lldb) Launch CplusAsan** — build + debug the main binary. Pick gdb on Linux, lldb on macOS.
- **(gdb) Run unit_tests** / **(lldb) Run unit_tests** — build + debug the test binary directly. Set breakpoints in any `Test*.cpp` and hit F5.

The pre-launch task is `cmake build`, so the binary is always up-to-date when you start a debug session.

If you don't use VSCode, attach from the command line:

```bash
gdb --args ./build/CplusAsan     # Linux
lldb ./build/CplusAsan           # macOS
```

## Project layout

- `docs/` — design docs and plans (use `docs/plan-template.md`)
- `src/` — implementation (`.cpp`)
- `src/include/` — public headers (Google C++ style)
- `tests/` — GTest unit tests (`Test*.cpp`)

## Conventions

See `CLAUDE.md` at the project root.
