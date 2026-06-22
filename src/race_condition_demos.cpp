// src/race_condition_demos.cpp
// ThreadSanitizer 可捕获的线程竞争示例。
// 注意：这些函数必须在启用 TSan（而非 ASan）的构建中运行才能看到报告。

#include "race_condition_demos.h"

#include <iostream>
#include <thread>
#include <vector>

namespace race_condition_demos {

void data_race_on_counter() {
    std::cout << "[demo] data_race_on_counter" << std::endl;

    int counter = 0;
    constexpr int k_iterations = 100000;
    constexpr int k_threads = 4;

    std::vector<std::thread> threads;
    threads.reserve(k_threads);

    for (int i = 0; i < k_threads; ++i) {
        threads.emplace_back([&counter]() {
            for (int j = 0; j < k_iterations; ++j) {
                // 无锁/无原子保护：多个线程并发写同一个变量，构成 data race
                ++counter;
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "counter = " << counter << std::endl;
}

}  // namespace race_condition_demos
