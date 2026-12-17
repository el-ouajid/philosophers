# Philosophers

A C simulation of the dining philosophers problem. Each philosopher runs in a POSIX thread, and mutexes coordinate access to shared forks and shared state. The program logs state changes and monitors mealtimes.

## Build and run

On Linux, use a C compiler and Make.

```sh
make
./philosophers 5 800 200 200 3
```

The arguments are philosopher count, time to die, time to eat, time to sleep, and an optional meal target. Times are in milliseconds. This example asks each philosopher to eat three times.
