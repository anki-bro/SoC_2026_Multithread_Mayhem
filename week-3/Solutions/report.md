# Problem 1

I attempted Problems 1 and 2.

For Problem 1, I computed the sum, minimum, maximum, and average of the array. Each thread wrote its own partial results into its argument struct, and the main thread collected those values after `pthread_join` returned for that thread. I also verified the parallel result against a serial pass over the same data.

The dataset was a  array of 1,000,000 integers generated with `srand(42)`, mostly random values in the range `-1000` to `1000`, with a few fixed large positive and negative values inserted at regular positions.

The result was stable across repeated runs: the parallel sum, min, and max always matched the serial computation.

# Problem 2
Semaphore version replaced the Week 2 condition-variable signaling with `sem_wait` and `sem_post` to track empty and full slots, while the mutex still protects the shared buffer state. One thing that changed this week was how much simpler the semaphore-based bounded buffer felt once the empty/full counts were separated from the mutex-protected critical section.