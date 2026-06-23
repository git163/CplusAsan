// src/main.cpp
// 入口：通过命令行参数选择要运行的 sanitizer 示例。
// 示例：
//   ./build/CplusAsan heap-overflow-write
//   ./build/CplusAsan data-race          # 必须用 TSan 构建

#include <iostream>
#include <string_view>

#include "memory_corruption_demos.h"
#include "race_condition_demos.h"

namespace {

struct DemoEntry {
    std::string_view name;
    std::string_view description;
    void (*run)();
};

const DemoEntry k_demos[] = {
    {"heap-overflow-write", "堆缓冲区越界写入（ASan）", memory_corruption_demos::heap_buffer_overflow_write},
    {"heap-overflow-read", "堆缓冲区越界读取（ASan）", memory_corruption_demos::heap_buffer_overflow_read},
    {"use-after-free", "释放后使用（ASan）", memory_corruption_demos::use_after_free},
    {"double-free", "双重释放（ASan）", memory_corruption_demos::double_free},
    {"stack-overflow", "栈缓冲区越界（ASan）", memory_corruption_demos::stack_buffer_overflow},
    {"global-overflow", "全局缓冲区越界（ASan）", memory_corruption_demos::global_buffer_overflow},
    {"memory-leak", "内存泄漏（ASan）", memory_corruption_demos::memory_leak},
    {"iterator-invalidation", "vector 扩容后迭代器失效（ASan）", memory_corruption_demos::iterator_invalidation_after_reallocation},
    {"data-race", "多线程 data race（TSan）", race_condition_demos::data_race_on_counter},
};

void print_usage(const char* program) {
    std::cout << "Usage: " << program << " <demo-name>\n\n";
    std::cout << "Available demos:\n";
    for (const auto& demo : k_demos) {
        std::cout << "  " << demo.name << "\t" << demo.description << "\n";
    }
    std::cout << "\nNotes:\n";
    std::cout << "  - 内存类示例需要 ASan 构建：cmake -S . -B build-asan -DENABLE_ASAN=ON\n";
    std::cout << "  - data-race 需要 TSan 构建：cmake -S . -B build-tsan -DENABLE_TSAN=ON\n";
    std::cout << "  - ASan 与 TSan 不能同时启用\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return 1;
    }

    const std::string_view selected(argv[1]);
    if (selected == "--help" || selected == "-h") {
        print_usage(argv[0]);
        return 0;
    }

    for (const auto& demo : k_demos) {
        if (demo.name == selected) {
            demo.run();
            return 0;
        }
    }

    std::cerr << "Unknown demo: " << selected << "\n";
    print_usage(argv[0]);
    return 1;
}
