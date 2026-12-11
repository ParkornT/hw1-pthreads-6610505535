# HW1 Report: Counting Twin Primes with POSIX Threads

- **Name:**
- **Student ID:**
- **GitHub username:**
- **Final commit hash** (`git rev-parse HEAD`):

---

## 1. Machine

Copy these lines from `results/machine.txt`:

```
Model name:
CPU(s):
Thread(s) per core:
Core(s) per socket:
```

How many **physical** cores does your machine have? (Hint: CPU(s) ÷ Thread(s) per core.)

> Your answer:

---

## 2. Results

Paste the table printed by `make plot`:

| Threads | Block time (s) | Block speedup | Block eff. | Dynamic time (s) | Dynamic speedup | Dynamic eff. |
|---:|---:|---:|---:|---:|---:|---:|
|  |  |  |  |  |  |  |

Sequential time (median): ____ s

![Speedup plot](../results/speedup.png)

---

## 3. Questions

Answer in your own words. 3–6 sentences each is enough. Use your numbers.

### Q1. Block partition
Your block version does **not** reach the ideal speedup, even though every
thread checks the same *number of candidates* p. Why? Which thread finishes last,
and why? (Hint: look at how long `is_prime()` takes for a small `n` compared with a large `n`.)

> Your answer:

### Q2. Dynamic partition
Why does the dynamic version get closer to the ideal speedup?
A thread in the dynamic version gets chunks from all over the range, not one block.
How does your code make sure the final `largest` is still correct?

> Your answer:

### Q3. Chunk size
Run the dynamic version with your largest thread count `T` and three chunk sizes:

```bash
for c in 1 1000 1000000; do ./bin/twins_dynamic 10000000 T $c; done
```

| CHUNK | Time (s) |
|---:|---:|
| 1 | |
| 1000 | |
| 1000000 | |

Explain why a very small chunk and a very large chunk are both slower than 1000.

> Your answer:

### Q4. More threads than cores
Run the benchmark with more threads than you have physical cores, for example
`THREADS="1 2 4 8 16" make bench && make plot` (keep this plot separate, or
describe the numbers). What happens to the speedup, and why?

> Your answer:

### Q5. Data race
Run `./bin/race_demo 4` and paste the output:

```
(paste here)
```

Why is version 1 wrong? Why is version 3 much faster than version 2?
How did you use this idea in your HW1 code, for **both** the count and the largest pair?

> Your answer:

---

## 4. (Optional bonus) Anything else you tried

For example: timing each thread separately to show the load imbalance,
a cyclic partition (thread i checks i, i+T, i+2T, ...), or running on your own laptop.

---

## 5. Declaration (required)

Change `[ ]` to `[x]` to confirm:

- [ ] I wrote the code and the answers in this report myself, without AI tools and without code from other students.

**Help I received** (classmates you discussed ideas with, TA or instructor help, websites or books other than the course materials; write "None" if none):

> 

**Name:**
**Date:**
