*This project has been created as part of the 42 curriculum by harnakam.*

# Codexion

## Description

Codexion simulates coders sitting around a circular table. Each coder needs both adjacent USB dongles to compile, releases them before debugging, then refactors and requests the pair again. All durations and log timestamps are in milliseconds. The simulation ends at the first burnout or when every coder has completed the requested number of compiles.

## Instructions

Build with a C compiler, POSIX threads and Make. No installation step is required.

```sh
make
./codexion 4 500 40 30 20 5 10 edf
```

Supply these eight arguments in order.

```text
number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown fifo|edf
```

Use decimal nonnegative integers and at least one coder. A zero compile target ends immediately. A single coder cannot acquire two distinct dongles and reaches burnout for any positive target. Use `make clean` to remove object and dependency files, or `make fclean` to remove the executable as well.

## Blocking cases handled

- **Deadlock.** A coder reserves both dongles in one critical section. This eliminates hold-and-wait, one of the four necessary Coffman conditions alongside mutual exclusion, no preemption and circular wait.
- **Starvation.** Each dongle has a two-entry binary min-heap because only its neighbors can request it. FIFO orders requests by arrival ticket. EDF orders them by last compile start (all coders have the same burnout interval), then by ticket. Both heaps use the same ordering, so competing requests cannot outrank each other on opposite sides.
- **Cooldown.** Release records the earliest reuse time on each dongle. A coder at the head of both heaps sleeps until the later cooldown ends.
- **Burnout.** A dedicated monitor waits for the earliest deadline. A compile start wakes it to recalculate. Workers check their own deadline before reserving a pair. The monitor compares the final completion time with the earliest deadline when both termination conditions are close.
- **Logging.** Workers and the monitor write each timestamped line under the simulation mutex. Burnout sets the stop flag in the same critical section.

## Thread synchronization mechanisms

One `pthread_mutex_t` protects the dongle heaps, ownership, timestamps, counters, stop flag and output. The main thread holds it during startup so workers and the monitor share a common start time. A worker atomically checks the roots of both heaps and marks both dongles held before another worker can inspect them.

A shared `pthread_cond_t` wakes waiters on resource release, deadline changes and shutdown. Condition waits release the mutex while sleeping and reacquire it before rechecking state. Phase durations and deadlines use monotonic time. For a finite deadline, a thread releases the mutex and sleeps in relative intervals of up to two milliseconds, checking the monotonic clock and shared state after each interval. This keeps wall-clock corrections from extending the wait. A request blocked on ownership or queue order sleeps on the condition variable until a state change. Main joins all created threads before destroying synchronization objects.

## Resources

- The local project specification defines the log format, scheduling policies and termination rules. [Japanese subject](ja.subject.pdf)
- The POSIX reference describes condition waits and mutex reacquisition. [pthread_cond_timedwait](https://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_cond_timedwait.html)

### AI Usage
