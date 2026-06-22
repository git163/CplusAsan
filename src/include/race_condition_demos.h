// src/include/race_condition_demos.h
// ThreadSanitizer 可检测的线程竞争示例接口。

#ifndef RACE_CONDITION_DEMOS_H_
#define RACE_CONDITION_DEMOS_H_

namespace race_condition_demos {

// 两个线程无保护地读写同一变量，构成 data race
void data_race_on_counter();

}  // namespace race_condition_demos

#endif  // RACE_CONDITION_DEMOS_H_
