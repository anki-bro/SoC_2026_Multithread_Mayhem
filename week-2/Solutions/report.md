# Problem 1

The original `parallel_sum` shows clear variation across runs: two sample runs produced 3433718 and 3431268 respectively. The fixed `parallel_sum_fixed` produced the correct result (10000000) consistently.

**Timing Reflection**

Timed `parallel_sum_fixed` ran in about 0.9s, whereas the racy `parallel_sum` ran in about 0.12s.

The fixed version is slower because it takes a mutex around each addition, introducing heavy synchronization overhead (lock/unlock, cache contention and CPU time spent in system/user on coordination). Most of the extra time is spent in synchronization rather than the arithmetic itself.

# Problem 2

I tested the producer-consumer solution with `BUFFER_SIZE` set to `1` the program remained correct in this edge case: across repeated runs, `Produced items` matched `Consumed items` (3000) and `Produced sum` matched `Consumed sum` (4498500), confirming no lost or duplicated items. I also tested both condition-variable wake-up strategies in `buffer.h`: `pthread_cond_signal` (default) and `pthread_cond_broadcast`. Both were correct because waits use `while` loops, so extra wakeups are safely re-checked. For this workload (3 producers, 2 consumers, capacity 1),the key conclusion is correctness is unchanged, while performance can vary with scheduling and workload size. I also fixed a separate race by protecting `produced_sum` and `consumed_sum` updates with a dedicated mutex (`sum_lock`).

