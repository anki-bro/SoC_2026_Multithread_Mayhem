# Problem 1

I compiled each example with `gcc -Wall -pthread` and ran the executables 10 times in a row. The results below summarize what changed across runs and whether each program stayed correct.

## hello_thread

Expected output: five `Hello from thread N` lines, one for each thread ID from 0 to 4, followed by `Main thread: all done.`

Observed range: the thread messages appeared in different orders across runs, but all five IDs showed up every time.

## race_counter

Expected output: `Final counter: 2000000`

Observed range in the base build: `Final counter` varied from 1005094 to 1613681 in my 10 runs, always below the expected value.

Correctness: 0/10 runs were correct in the base build.

Variations:

- With `ITERS = 1000`, the bug did not show up in my 10 runs. Every run printed `Final counter: 2000`. The smaller workload likely reduced the chance of the two threads interleaving badly enough to lose updates.
- With `ITERS = 100000000`, the bug showed up very reliably. All 10 runs were wrong, with `Final counter` ranging from 105916770 to 119858970.
- With `-O2`, my 10 runs were all correct and printed `Final counter: 2000000`. The race was still present in the code, but the optimized build changed timing enough that the bad interleaving did not appear in these runs.
## parallel_sum

Expected output: `Computed sum: 10000000`

Observed range: `Computed sum` varied from 2705573 to 4578428 in my 10 runs.

Correctness: 0/10 runs were correct.

## bank_chaos

Expected output: the account should end at `Final balance: 0`, with the successful withdrawal counts staying consistent with a correct accounting model.

Observed range: `Final balance` was either `0` or `-1` in my 10 runs. Alice's successful-withdrawal count ranged from 0 to 11875, and Bob's ranged from 0 to 14365.

Correctness: the final balance was `0` in 9/10 runs, but one run went negative and the success counts varied widely, so the output was not reliably correct.

# Problem 2
To make the race easier to see, I changed the update logic from a single `counter++` into three separate steps with a for no-operation loop for a busy-wait in between: read `counter` into a temporary variable, pause briefly in for loop, add 1, then write the value back. That makes the read-modify-write sequence last longer, so the two threads have a bigger window to overlap and overwrite each other’s updates.

# Problem 3
I ran `word_count` on `mobydick.txt` with different thread counts to compare the results. At 1,000 threads it printed `Word count: 115314`, at 10,000 threads it printed `Word count: 115293`, and at 9,000 threads it varied slightly across runs between `Word count: 115300`, `Word count: 115302`, and `Word count: 115314`. When I increased the thread count to 100,000, the program crashed with a segmentation fault.
