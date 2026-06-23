// src/include/memory_corruption_demos.h
// ASan 可检测的内存损坏示例接口。

#ifndef MEMORY_CORRUPTION_DEMOS_H_
#define MEMORY_CORRUPTION_DEMOS_H_

namespace memory_corruption_demos {

// 堆缓冲区越界写入（heap-buffer-overflow）
void heap_buffer_overflow_write();

// 堆缓冲区越界读取（heap-buffer-overflow on read）
void heap_buffer_overflow_read();

// 释放后使用（use-after-free）
void use_after_free();

// 双重释放（double-free）
void double_free();

// 栈缓冲区越界（stack-buffer-overflow）
void stack_buffer_overflow();

// 全局缓冲区越界（global-buffer-overflow）
void global_buffer_overflow();

// 内存泄漏（memory leak）
void memory_leak();

// vector 扩容后指针/引用/迭代器失效（iterator invalidation）
void iterator_invalidation_after_reallocation();

}  // namespace memory_corruption_demos

#endif  // MEMORY_CORRUPTION_DEMOS_H_
