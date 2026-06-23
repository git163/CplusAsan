# Sanitizer 示例运行报告

- 生成时间: 2026-06-24 07:52:01
- 运行环境: Darwin
- ASan 二进制: ./build-asan/CplusAsan
- TSan 二进制: ./build-tsan/CplusAsan

## 摘要

| 用例 | Sanitizer | 结果 | 退出码 |
|---|---|---|---|
| heap-overflow-write | ASan | ✅ 检测到问题 | 134 |
| heap-overflow-read | ASan | ✅ 检测到问题 | 134 |
| use-after-free | ASan | ✅ 检测到问题 | 134 |
| double-free | ASan | ✅ 检测到问题 | 134 |
| stack-overflow | ASan | ✅ 检测到问题 | 134 |
| global-overflow | ASan | ✅ 检测到问题 | 134 |
| memory-leak | ASan | ⚠️  当前平台不支持（macOS leak detection 未实现） | 0 |
| iterator-invalidation | ASan | ✅ 检测到问题 | 134 |
| data-race | TSan | ✅ 检测到问题 | 134 |

## 汇总

- ✅ 检测到问题：8
- ⚠️  跳过（平台限制）：1
- ❌ 未检测到问题：0
- 总计：9

## 详细输出

### heap-overflow-write (ASan)

```
[demo] heap_buffer_overflow_write
=================================================================
==71510==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x604000000438 at pc 0x000100d0a670 bp 0x00016f0f6410 sp 0x00016f0f6408
WRITE of size 4 at 0x604000000438 thread T0
    #0 0x000100d0a66c in memory_corruption_demos::heap_buffer_overflow_write() memory_corruption_demos.cpp:21
    #1 0x000100d097a8 in main main.cpp:61
    #2 0x000186dd6b94  (<unknown module>)

0x604000000438 is located 0 bytes after 40-byte region [0x604000000410,0x604000000438)
allocated by thread T0 here:
    #0 0x0001015236e4 in _Znwm+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4b6e4)
    #1 0x000100d0c4a4 in std::__1::vector<int, std::__1::allocator<int>>::vector[abi:ne190102](unsigned long, int const&) vector:465
    #2 0x000100d0a56c in memory_corruption_demos::heap_buffer_overflow_write() memory_corruption_demos.cpp:18
    #3 0x000100d097a8 in main main.cpp:61
    #4 0x000186dd6b94  (<unknown module>)

SUMMARY: AddressSanitizer: heap-buffer-overflow memory_corruption_demos.cpp:21 in memory_corruption_demos::heap_buffer_overflow_write()
Shadow bytes around the buggy address:
  0x604000000180: fa fa 00 00 00 00 00 05 fa fa 00 00 00 00 00 00
  0x604000000200: fa fa 00 00 00 00 00 05 fa fa 00 00 00 00 00 00
  0x604000000280: fa fa 00 00 00 00 00 07 fa fa 00 00 00 00 00 00
  0x604000000300: fa fa 00 00 00 00 00 00 fa fa 00 00 00 00 00 00
  0x604000000380: fa fa 00 00 00 00 00 05 fa fa fd fd fd fd fd fd
=>0x604000000400: fa fa 00 00 00 00 00[fa]fa fa fa fa fa fa fa fa
  0x604000000480: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000500: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000580: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000600: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000680: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
  Stack mid redzone:       f2
  Stack right redzone:     f3
  Stack after return:      f5
  Stack use after scope:   f8
  Global redzone:          f9
... (truncated, total       49 lines)
```

- exit code: 134
- 关键摘要：
  ==71510==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x604000000438 at pc 0x000100d0a670 bp 0x00016f0f6410 sp 0x00016f0f6408
  SUMMARY: AddressSanitizer: heap-buffer-overflow memory_corruption_demos.cpp:21 in memory_corruption_demos::heap_buffer_overflow_write()

### heap-overflow-read (ASan)

```
[demo] heap_buffer_overflow_read
=================================================================
==71526==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x604000000438 at pc 0x000100faaa34 bp 0x00016ee56430 sp 0x00016ee56428
READ of size 4 at 0x604000000438 thread T0
    #0 0x000100faaa30 in memory_corruption_demos::heap_buffer_overflow_read() memory_corruption_demos.cpp:28
    #1 0x000100fa97a8 in main main.cpp:61
    #2 0x000186dd6b94  (<unknown module>)

0x604000000438 is located 0 bytes after 40-byte region [0x604000000410,0x604000000438)
allocated by thread T0 here:
    #0 0x00010189f6e4 in _Znwm+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4b6e4)
    #1 0x000100fac4a4 in std::__1::vector<int, std::__1::allocator<int>>::vector[abi:ne190102](unsigned long, int const&) vector:465
    #2 0x000100faa934 in memory_corruption_demos::heap_buffer_overflow_read() memory_corruption_demos.cpp:26
    #3 0x000100fa97a8 in main main.cpp:61
    #4 0x000186dd6b94  (<unknown module>)

SUMMARY: AddressSanitizer: heap-buffer-overflow memory_corruption_demos.cpp:28 in memory_corruption_demos::heap_buffer_overflow_read()
Shadow bytes around the buggy address:
  0x604000000180: fa fa 00 00 00 00 00 05 fa fa 00 00 00 00 00 00
  0x604000000200: fa fa 00 00 00 00 00 05 fa fa 00 00 00 00 00 00
  0x604000000280: fa fa 00 00 00 00 00 07 fa fa 00 00 00 00 00 00
  0x604000000300: fa fa 00 00 00 00 00 00 fa fa 00 00 00 00 00 00
  0x604000000380: fa fa 00 00 00 00 00 05 fa fa fd fd fd fd fd fd
=>0x604000000400: fa fa 00 00 00 00 00[fa]fa fa fa fa fa fa fa fa
  0x604000000480: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000500: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000580: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000600: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x604000000680: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
  Stack mid redzone:       f2
  Stack right redzone:     f3
  Stack after return:      f5
  Stack use after scope:   f8
  Global redzone:          f9
... (truncated, total       49 lines)
```

- exit code: 134
- 关键摘要：
  ==71526==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x604000000438 at pc 0x000100faaa34 bp 0x00016ee56430 sp 0x00016ee56428
  SUMMARY: AddressSanitizer: heap-buffer-overflow memory_corruption_demos.cpp:28 in memory_corruption_demos::heap_buffer_overflow_read()

### use-after-free (ASan)

```
[demo] use_after_free
=================================================================
==71542==ERROR: AddressSanitizer: heap-use-after-free on address 0x6020000000f0 at pc 0x000104beacdc bp 0x00016b216470 sp 0x00016b216468
READ of size 4 at 0x6020000000f0 thread T0
    #0 0x000104beacd8 in memory_corruption_demos::use_after_free() memory_corruption_demos.cpp:37
    #1 0x000104be97a8 in main main.cpp:61
    #2 0x000186dd6b94  (<unknown module>)

0x6020000000f0 is located 0 bytes inside of 4-byte region [0x6020000000f0,0x6020000000f4)
freed by thread T0 here:
    #0 0x0001052d3b0c in _ZdlPv+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4bb0c)
    #1 0x000104beac10 in memory_corruption_demos::use_after_free() memory_corruption_demos.cpp:35
    #2 0x000104be97a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

previously allocated by thread T0 here:
    #0 0x0001052d36e4 in _Znwm+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4b6e4)
    #1 0x000104beac08 in memory_corruption_demos::use_after_free() memory_corruption_demos.cpp:34
    #2 0x000104be97a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

SUMMARY: AddressSanitizer: heap-use-after-free memory_corruption_demos.cpp:37 in memory_corruption_demos::use_after_free()
Shadow bytes around the buggy address:
  0x601ffffffe00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x601ffffffe80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x601fffffff00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x601fffffff80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x602000000000: fa fa fd fa fa fa fd fd fa fa fd fd fa fa 00 05
=>0x602000000080: fa fa 00 00 fa fa 00 04 fa fa 00 00 fa fa[fd]fa
  0x602000000100: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000180: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000200: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000280: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000300: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
... (truncated, total       54 lines)
```

- exit code: 134
- 关键摘要：
  ==71542==ERROR: AddressSanitizer: heap-use-after-free on address 0x6020000000f0 at pc 0x000104beacdc bp 0x00016b216470 sp 0x00016b216468
  SUMMARY: AddressSanitizer: heap-use-after-free memory_corruption_demos.cpp:37 in memory_corruption_demos::use_after_free()

### double-free (ASan)

```
[demo] double_free
=================================================================
==71558==ERROR: AddressSanitizer: attempting double-free on 0x6020000000f0 in thread T0:
    #0 0x00010311fb0c in _ZdlPv+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4bb0c)
    #1 0x000102a96efc in memory_corruption_demos::double_free() memory_corruption_demos.cpp:49
    #2 0x000102a957a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

0x6020000000f0 is located 0 bytes inside of 4-byte region [0x6020000000f0,0x6020000000f4)
freed by thread T0 here:
    #0 0x00010311fb0c in _ZdlPv+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4bb0c)
    #1 0x000102a96ef4 in memory_corruption_demos::double_free() memory_corruption_demos.cpp:47
    #2 0x000102a957a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

previously allocated by thread T0 here:
    #0 0x00010311f6e4 in _Znwm+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4b6e4)
    #1 0x000102a96d50 in memory_corruption_demos::allocate_int() memory_corruption_demos.cpp:42
    #2 0x000102a96ee4 in memory_corruption_demos::double_free() memory_corruption_demos.cpp:46
    #3 0x000102a957a8 in main main.cpp:61
    #4 0x000186dd6b94  (<unknown module>)

SUMMARY: AddressSanitizer: double-free memory_corruption_demos.cpp:49 in memory_corruption_demos::double_free()
==71558==ABORTING
```

- exit code: 134
- 关键摘要：
  ==71558==ERROR: AddressSanitizer: attempting double-free on 0x6020000000f0 in thread T0:
  SUMMARY: AddressSanitizer: double-free memory_corruption_demos.cpp:49 in memory_corruption_demos::double_free()

### stack-overflow (ASan)

```
[demo] stack_buffer_overflow
=================================================================
==71574==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x00016fdea49a at pc 0x0001000171c0 bp 0x00016fdea400 sp 0x00016fdea3f8
WRITE of size 1 at 0x00016fdea49a thread T0
    #0 0x0001000171bc in memory_corruption_demos::fill_buffer(char*, unsigned long) memory_corruption_demos.cpp:55
    #1 0x00010001734c in memory_corruption_demos::stack_buffer_overflow() memory_corruption_demos.cpp:63
    #2 0x0001000157a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

Address 0x00016fdea49a is located in stack of thread T0 at offset 122 in frame
    #0 0x0001000171d0 in memory_corruption_demos::stack_buffer_overflow() memory_corruption_demos.cpp:59

  This frame has 4 object(s):
    [32, 40) 'ref.tmp.i.i7'
    [64, 72) 'ref.tmp.i.i'
    [96, 97) '__c.addr.i'
    [112, 122) 'buf' (line 61) <== Memory access at offset 122 overflows this variable
HINT: this may be a false positive if your program uses some custom stack unwind mechanism, swapcontext or vfork
      (longjmp and C++ exceptions *are* supported)
SUMMARY: AddressSanitizer: stack-buffer-overflow memory_corruption_demos.cpp:55 in memory_corruption_demos::fill_buffer(char*, unsigned long)
Shadow bytes around the buggy address:
  0x00016fdea200: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea300: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea380: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea400: 00 00 00 00 f1 f1 f1 f1 f8 f2 f2 f2 f8 f2 f2 f2
=>0x00016fdea480: f8 f2 00[02]f3 f3 f3 f3 00 00 00 00 00 00 00 00
  0x00016fdea500: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea580: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea600: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea680: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x00016fdea700: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
  Stack mid redzone:       f2
  Stack right redzone:     f3
... (truncated, total       52 lines)
```

- exit code: 134
- 关键摘要：
  ==71574==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x00016fdea49a at pc 0x0001000171c0 bp 0x00016fdea400 sp 0x00016fdea3f8
  SUMMARY: AddressSanitizer: stack-buffer-overflow memory_corruption_demos.cpp:55 in memory_corruption_demos::fill_buffer(char*, unsigned long)

### global-overflow (ASan)

```
[demo] global_buffer_overflow
=================================================================
==71590==ERROR: AddressSanitizer: global-buffer-overflow on address 0x000104fc106a at pc 0x000104fb31c0 bp 0x00016ae4e420 sp 0x00016ae4e418
WRITE of size 1 at 0x000104fc106a thread T0
    #0 0x000104fb31bc in memory_corruption_demos::fill_buffer(char*, unsigned long) memory_corruption_demos.cpp:55
    #1 0x000104fb36d8 in memory_corruption_demos::global_buffer_overflow() memory_corruption_demos.cpp:76
    #2 0x000104fb17a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

0x000104fc106a is located 0 bytes after global variable 'memory_corruption_demos::(anonymous namespace)::g_buf' defined in '/Users/tshua/respo/Code/CplusAsan/src/memory_corruption_demos.cpp' (0x000104fc1060) of size 10
SUMMARY: AddressSanitizer: global-buffer-overflow memory_corruption_demos.cpp:55 in memory_corruption_demos::fill_buffer(char*, unsigned long)
Shadow bytes around the buggy address:
  0x000104fc0d80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc0e00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc0e80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc0f00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc0f80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
=>0x000104fc1000: 00 00 00 00 00 00 00 00 00 00 00 00 00[02]f9 f9
  0x000104fc1080: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc1100: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc1180: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc1200: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x000104fc1280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
  Stack left redzone:      f1
  Stack mid redzone:       f2
  Stack right redzone:     f3
  Stack after return:      f5
  Stack use after scope:   f8
  Global redzone:          f9
  Global init order:       f6
  Poisoned by user:        f7
  Container overflow:      fc
  Array cookie:            ac
  Intra object redzone:    bb
  ASan internal:           fe
... (truncated, total       43 lines)
```

- exit code: 134
- 关键摘要：
  ==71590==ERROR: AddressSanitizer: global-buffer-overflow on address 0x000104fc106a at pc 0x000104fb31c0 bp 0x00016ae4e420 sp 0x00016ae4e418
  SUMMARY: AddressSanitizer: global-buffer-overflow memory_corruption_demos.cpp:55 in memory_corruption_demos::fill_buffer(char*, unsigned long)

### memory-leak (ASan)

```
[demo] memory_leak
```

- exit code: 0

### iterator-invalidation (ASan)

```
[demo] iterator_invalidation_after_reallocation
=================================================================
==71619==ERROR: AddressSanitizer: heap-use-after-free on address 0x6020000000f0 at pc 0x000104640190 bp 0x00016b7c2350 sp 0x00016b7c2348
READ of size 4 at 0x6020000000f0 thread T0
    #0 0x00010464018c in memory_corruption_demos::iterator_invalidation_after_reallocation() memory_corruption_demos.cpp:106
    #1 0x00010463d7a8 in main main.cpp:61
    #2 0x000186dd6b94  (<unknown module>)

0x6020000000f0 is located 0 bytes inside of 12-byte region [0x6020000000f0,0x6020000000fc)
freed by thread T0 here:
    #0 0x000104e27b0c in _ZdlPv+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4bb0c)
    #1 0x000104640bc4 in int* std::__1::vector<int, std::__1::allocator<int>>::__push_back_slow_path<int const&>(int const&) vector:1504
    #2 0x00010463fd88 in memory_corruption_demos::iterator_invalidation_after_reallocation() memory_corruption_demos.cpp:101
    #3 0x00010463d7a8 in main main.cpp:61
    #4 0x000186dd6b94  (<unknown module>)

previously allocated by thread T0 here:
    #0 0x000104e276e4 in _Znwm+0x74 (libclang_rt.asan_osx_dynamic.dylib:arm64e+0x4b6e4)
    #1 0x00010463fce4 in memory_corruption_demos::iterator_invalidation_after_reallocation() memory_corruption_demos.cpp:90
    #2 0x00010463d7a8 in main main.cpp:61
    #3 0x000186dd6b94  (<unknown module>)

SUMMARY: AddressSanitizer: heap-use-after-free memory_corruption_demos.cpp:106 in memory_corruption_demos::iterator_invalidation_after_reallocation()
Shadow bytes around the buggy address:
  0x601ffffffe00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x601ffffffe80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x601fffffff00: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x601fffffff80: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
  0x602000000000: fa fa fd fa fa fa fd fd fa fa fd fd fa fa 00 05
=>0x602000000080: fa fa 00 00 fa fa 00 04 fa fa 00 00 fa fa[fd]fd
  0x602000000100: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000180: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000200: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000280: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
  0x602000000300: fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa fa
Shadow byte legend (one shadow byte represents 8 application bytes):
  Addressable:           00
  Partially addressable: 01 02 03 04 05 06 07 
  Heap left redzone:       fa
  Freed heap region:       fd
... (truncated, total       56 lines)
```

- exit code: 134
- 关键摘要：
  ==71619==ERROR: AddressSanitizer: heap-use-after-free on address 0x6020000000f0 at pc 0x000104640190 bp 0x00016b7c2350 sp 0x00016b7c2348
  SUMMARY: AddressSanitizer: heap-use-after-free memory_corruption_demos.cpp:106 in memory_corruption_demos::iterator_invalidation_after_reallocation()

### data-race (TSan)

```
[demo] data_race_on_counter
==================
WARNING: ThreadSanitizer: data race (pid=71635)
  Write of size 4 at 0x00016b7ce4ac by thread T2:
    #0 void* std::__1::__thread_proxy[abi:ne190102]<std::__1::tuple<std::__1::unique_ptr<std::__1::__thread_struct, std::__1::default_delete<std::__1::__thread_struct>>, race_condition_demos::data_race_on_counter()::$_0>>(void*) thread.h:207 (CplusAsan:arm64+0x100003358)

  Previous write of size 4 at 0x00016b7ce4ac by thread T1:
    #0 void* std::__1::__thread_proxy[abi:ne190102]<std::__1::tuple<std::__1::unique_ptr<std::__1::__thread_struct, std::__1::default_delete<std::__1::__thread_struct>>, race_condition_demos::data_race_on_counter()::$_0>>(void*) thread.h:207 (CplusAsan:arm64+0x100003358)

  Location is stack of main thread.

  Thread T2 (tid=14593333, running) created by main thread at:
    #0 pthread_create <null> (libclang_rt.tsan_osx_dynamic.dylib:arm64e+0x32b00)
    #1 void std::__1::allocator_traits<std::__1::allocator<std::__1::thread>>::construct[abi:ne190102]<std::__1::thread, race_condition_demos::data_race_on_counter()::$_0, 0>(std::__1::allocator<std::__1::thread>&, std::__1::thread*, race_condition_demos::data_race_on_counter()::$_0&&) allocator_traits.h:319 (CplusAsan:arm64+0x100003274)
    #2 race_condition_demos::data_race_on_counter() race_condition_demos.cpp:24 (CplusAsan:arm64+0x100002c60)
    #3 main main.cpp:61 (CplusAsan:arm64+0x1000015ec)

  Thread T1 (tid=14593332, finished) created by main thread at:
    #0 pthread_create <null> (libclang_rt.tsan_osx_dynamic.dylib:arm64e+0x32b00)
    #1 void std::__1::allocator_traits<std::__1::allocator<std::__1::thread>>::construct[abi:ne190102]<std::__1::thread, race_condition_demos::data_race_on_counter()::$_0, 0>(std::__1::allocator<std::__1::thread>&, std::__1::thread*, race_condition_demos::data_race_on_counter()::$_0&&) allocator_traits.h:319 (CplusAsan:arm64+0x100003274)
    #2 race_condition_demos::data_race_on_counter() race_condition_demos.cpp:24 (CplusAsan:arm64+0x100002c60)
    #3 main main.cpp:61 (CplusAsan:arm64+0x1000015ec)

SUMMARY: ThreadSanitizer: data race thread.h:207 in void* std::__1::__thread_proxy[abi:ne190102]<std::__1::tuple<std::__1::unique_ptr<std::__1::__thread_struct, std::__1::default_delete<std::__1::__thread_struct>>, race_condition_demos::data_race_on_counter()::$_0>>(void*)
==================
counter = 300000
ThreadSanitizer: reported 1 warnings
```

- exit code: 134
- 关键摘要：
  WARNING: ThreadSanitizer: data race (pid=71635)
  SUMMARY: ThreadSanitizer: data race thread.h:207 in void* std::__1::__thread_proxy[abi:ne190102]<std::__1::tuple<std::__1::unique_ptr<std::__1::__thread_struct, std::__1::default_delete<std::__1::__thread_struct>>, race_condition_demos::data_race_on_counter()::$_0>>(void*)
  ThreadSanitizer: reported 1 warnings
