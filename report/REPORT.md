# HW1 Report: Counting Twin Primes with POSIX Threads

- **Name:** Parkorn Tuntiwattanakhul
- **Student ID:** 6610505535
- **GitHub username:** Cerulean / ParkornT
- **Final commit hash** (`git rev-parse HEAD`): 9c5dac7ee1abc9545038d22a04fbed1027866a4d

---

## 1. Machine

Copy these lines from `results/machine.txt`:
# date: 2026-12-11 08:13 UTC
# nproc: 32

```
Model name: ROG Strix G16 G614PM_G614PM
CPU(s): 32
Thread(s) per core: 2
Core(s) per socket: 16
```

How many **physical** cores does your machine have? (Hint: CPU(s) ÷ Thread(s) per core.)

> Your answer: 16

---

## 2. Results

Paste the table printed by `make plot`:

| Threads | Block time (s) | Block speedup | Block eff. | Dynamic time (s) | Dynamic speedup | Dynamic eff. |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 1.305 | 1.00 | 1.00 | 1.313 | 1.00 | 1.00 |
| 2 | 0.827 | 1.58 | 0.79 | 0.658 | 1.99 | 1.00 |
| 4 | 0.446 | 2.94 | 0.73 | 0.341 | 3.84 | 0.96 |
| 8 | 0.248 | 5.27 | 0.66 | 0.189 | 6.94 | 0.87 |
| 16 | 0.148 | 8.86 | 0.55 | 0.121 | 10.79 | 0.67 |
| 32 | 0.112 | 11.73 | 0.37 | 0.084 | 15.62 | 0.49 |


Sequential time (median): 1.31 s

![Speedup plot](../results/speedup.png)

![alt text](speedup.png)

---

## 3. Questions

Answer in your own words. 3–6 sentences each is enough. Use your numbers.

### Q1. Block partition
Your block version does **not** reach the ideal speedup, even though every
thread checks the same *number of candidates* p. Why? Which thread finishes last,
and why? (Hint: look at how long `is_prime()` takes for a small `n` compared with a large `n`.)

> Your answer: The blocks have the same number of candidates but not the same amount of work

### Q2. Dynamic partition
Why does the dynamic version get closer to the ideal speedup?
A thread in the dynamic version gets chunks from all over the range, not one block.
How does your code make sure the final `largest` is still correct?

> Your answer: Every thread is busy because they ask for more task after every finished one

### Q3. Chunk size
Run the dynamic version with your largest thread count `T` and three chunk sizes:

```bash
for c in 1 1000 1000000; do ./bin/twins_dynamic 10000000 T $c; done
```
twins=58980 largest=9999971 time=0.904217
twins=58980 largest=9999971 time=0.642079
twins=58980 largest=9999971 time=0.675283

Explain why a very small chunk and a very large chunk are both slower than 1000.

> Your answer: Chunk 1 is slow because very candidate needs its own get_chunk() call, CHUNK = 1,000,000  is slow because there are only about 10 chunks for 32 threads, so 22 threads get no work at all

### Q4. More threads than cores
Run the benchmark with more threads than you have physical cores, for example
`THREADS="1 2 4 8 16" make bench && make plot` (keep this plot separate, or
describe the numbers). What happens to the speedup, and why?

> Your answer:

| Threads | Block time (s) | Dynamic time (s) |
|---:|---:|---:|
| 16 | 0.140 | 0.111 |
| 32 | 0.111 | 0.080 |
| 64 | 0.094 | 0.080 |

### Q5. Data race
Run `./bin/race_demo 4` and paste the output:

```
$ ./bin/race_demo 4
4 threads x 2000000 increments
1. no lock             result=3531435    expected=8000000    WRONG  (0.015 s)
2. mutex every time    result=8000000    expected=8000000    OK     (0.104 s)
3. local + combine     result=8000000    expected=8000000    OK     (0.001 s)

```

Why is version 1 wrong? Why is version 3 much faster than version 2?
How did you use this idea in your HW1 code, for **both** the count and the largest pair?

> Your answer: version 1 is not one step: it is read, add 1, write. Two threads can read
> the same old value, both add 1, and both write back. So there is a data race

---

## 4. (Optional bonus) Anything else you tried

For example: timing each thread separately to show the load imbalance,
a cyclic partition (thread i checks i, i+T, i+2T, ...), or running on your own laptop.

---

## 5. Declaration (required)

Change `[ ]` to `[x]` to confirm:

- [ ] I wrote the code and the answers in this report myself, without AI tools and without code from other students.

**Help I received** (classmates you discussed ideas with, TA or instructor help, websites or books other than the course materials; write "None" if none): Friend: Film, geeksforgeeks.org/c, ChatGPT

**Name:** Parkorn Tuntiwattanakhul
**Date:** 11/12/2026
