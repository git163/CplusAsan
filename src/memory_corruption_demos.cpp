// src/memory_corruption_demos.cpp
// AddressSanitizer 可捕获的各类内存错误示例。
// 这些函数本身会故意触发问题，必须在启用 ASan 的构建中运行才能看到报告。

#include "memory_corruption_demos.h"

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>

namespace memory_corruption_demos {

// 用 volatile 防止编译器把无意义的写入优化掉。
// ASan 会在越界访问时立即报错，即使还没有真正覆盖到别人的内存。
void heap_buffer_overflow_write() {
    std::cout << "[demo] heap_buffer_overflow_write" << std::endl;
    std::vector<int> v(10, 0);
    // 访问 v[10]，数组只有 0..9 有效
    volatile int value = 42;
    v[10] = value;
}

void heap_buffer_overflow_read() {
    std::cout << "[demo] heap_buffer_overflow_read" << std::endl;
    std::vector<int> v(10, 1);
    // 读取越界位置；ASan 会报 heap-buffer-overflow on read
    volatile int value = v[10];
    (void)value;
}

void use_after_free() {
    std::cout << "[demo] use_after_free" << std::endl;
    int* p = new int(42);
    delete p;
    // p 已经无效；ASan 会报 heap-use-after-free
    volatile int value = *p;
    (void)value;
}

// 用 noinline + 返回指针，阻止编译器基于“double-free 是 UB”把第二次 delete 优化掉。
__attribute__((noinline)) int* allocate_int() { return new int(42); }

void double_free() {
    std::cout << "[demo] double_free" << std::endl;
    int* p = allocate_int();
    delete p;
    // 重复释放同一块内存；ASan 会报 attempting double-free
    delete p;
}

// 用 noinline + 运行期长度，阻止编译器把越界写入优化掉。
__attribute__((noinline)) void fill_buffer(char* buf, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        buf[i] = static_cast<char>('a' + (i % 26));
    }
}

void stack_buffer_overflow() {
    std::cout << "[demo] stack_buffer_overflow" << std::endl;
    char buf[10];
    // 写入 12 字节，越出栈数组边界；ASan 会报 stack-buffer-overflow
    fill_buffer(buf, 12);
    // 让 buf 看起来还有用，防止整段被优化掉
    std::cout << buf[0] << std::endl;
}

// 全局数组，放在全局数据区
namespace {
char g_buf[10];
}  // namespace

void global_buffer_overflow() {
    std::cout << "[demo] global_buffer_overflow" << std::endl;
    // 写入 12 字节，越出全局数组边界；ASan 会报 global-buffer-overflow
    fill_buffer(g_buf, 12);
    std::cout << g_buf[0] << std::endl;
}

void memory_leak() {
    std::cout << "[demo] memory_leak" << std::endl;
    // 故意不释放，ASan 的泄漏检测会在进程退出时报告（默认开启）
    int* p = new int(42);
    (void)p;
}

void iterator_invalidation_after_reallocation() {
    std::cout << "[demo] iterator_invalidation_after_reallocation" << std::endl;

    std::vector<int> v = {1, 2, 3};

    // 保存指向第一个元素的指针、引用、迭代器。
    // 此时 v 的容量很可能等于大小（3），后续 push_back 会触发扩容，
    // 导致这些句柄全部失效。
    int* ptr = &v[0];
    int& ref = v[0];
    auto it = v.begin();

    // 触发扩容：新分配一块更大的内存，把旧元素搬过去，释放旧内存。
    for (int i = 0; i < 100; ++i) {
        v.push_back(i);
    }

    // 下面的访问都基于已经释放的旧内存，ASan 会捕获到 heap-use-after-free。
    // 注意：这种代码在普通构建下可能“碰巧”还能读到旧值，属于未定义行为。
    std::cout << "dangling pointer: " << *ptr << std::endl;
    std::cout << "dangling reference: " << ref << std::endl;
    std::cout << "dangling iterator: " << *it << std::endl;
}

}  // namespace memory_corruption_demos
