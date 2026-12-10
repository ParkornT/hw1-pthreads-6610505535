# HW1: Counting Primes with POSIX Threads

**Course:** Parallel and Distributed Computing
**Deadline:** `12 December 2026` (submit in Google Classroom)

In this homework you write two multithreaded C programs with **POSIX threads
(pthreads)** that count the prime numbers from 2 to N, and you **measure their
real speedup** on a multi-core machine.

You will learn:

- how to create, pass arguments to, and join threads (`pthread_create`, `pthread_join`)
- how to protect shared data with a mutex (`pthread_mutex_lock` / `unlock`)
- why giving every thread the *same number* of items does not always give the *same amount of work*
  (load imbalance), and how dynamic scheduling fixes it
- how to measure and report speedup and efficiency correctly

---

## What you have to do

| Part | File | Task |
|---|---|---|
| **A** | `src/primes_block.c` | Split `[2, N]` into **T contiguous blocks**, one per thread. Fill in the 4 `TODO`s. |
| **B** | `src/primes_dynamic.c` | Hand out numbers in **chunks** from a shared queue protected by a **mutex**. Fill in the 3 `TODO`s. |
| **C** | `report/REPORT.md` | Run the benchmark, make the speedup plot, and answer the questions. |

`src/primes_seq.c` is the sequential version. It is already finished: it gives
the correct answer and the baseline time.

### Rules

1. Use **POSIX threads** only. OpenMP, C++ `std::thread` and atomics are **not** allowed.
2. **Do not modify** `src/common.h`, `src/primes_seq.c`, `tests/`, or `scripts/`.
3. Keep the output line exactly as `print_result()` prints it. The tests read it.
4. Each thread counts into its **own** variable. Combine the counts after `pthread_join`.
5. Your program must work for **any** N ≥ 0 and T ≥ 1, including T > N.
6. **Push limit: at most 10 pushes before the deadline.** Each push over 10 costs 1 point.
   You don't need to push to test: `make test` in your Codespace runs the same tests
   instantly. Commit as often as you like; only **pushes** are counted. Each Actions run
   shows how many pushes you have used.
7. **No AI tools for this homework.** Don't use Copilot, ChatGPT, Claude, Gemini or similar
   tools to write your code or your report answers. AI features are switched off in the
   Codespace. Course notes, man pages (`man pthread_create`) and asking the instructor or
   TA are fine. See [Academic integrity](#academic-integrity).

---

## Step-by-step

### Step 0. Get a GitHub account (one time)

1. Create a free account at <https://github.com> if you don't have one.
2. **Recommended:** apply for the **GitHub Student Developer Pack** with your
   university email at <https://education.github.com/pack>. This raises your free
   Codespaces time from 120 to 180 core-hours per month.

### Step 1. Create your own copy of this repository

1. At the top of this page, click the green **Use this template** button, then **Create a new repository**.
2. Set **Owner** to your account and name the repository **exactly** `hw1-pthreads-<your student ID>`,
   for example `hw1-pthreads-6510500000`. The grader finds your work by this name.
3. Select **Private**. ⚠️ Public repositories let other students copy your work.
4. Click **Create repository**.

### Step 2. Give the instructor access

In **your** new repository, go to **Settings → Collaborators → Add people**,
and add **`cchantra`** with read access.
Your work cannot be graded if the instructor cannot open your repository.

### Step 3. Open a Codespace (cloud VS Code with a 4-core Linux machine)

1. In your repository, click **Code → Codespaces → ⋯ → New with options…**
2. Under **Machine type**, choose **4-core**. Don't choose a bigger machine: it uses up your free hours faster.
3. Click **Create codespace**. The first start takes 2–3 minutes while it installs gcc and Python.
4. When it's ready, the terminal at the bottom shows your CPU information. Note **CPU(s)** and **Thread(s) per core**.
5. Install **matplotlib** (needed by `make plot` in Step 7). In the terminal, run:

   ```bash
   pip install matplotlib
   python3 -c "import matplotlib; print('matplotlib OK')"
   ```

   You only need to do this once per Codespace.
> Working on your own Linux, WSL2 or macOS computer instead is fine:
> you need `gcc` (or `clang`), `make`, and `python3` with `matplotlib`.
> Clone your repository and follow the same steps.

### Step 4. Warm up

In the Codespace terminal, run:

```bash
make                      # build everything into bin/
./bin/hello_pthreads 4    # how to create threads, pass arguments, and join
./bin/race_demo 4         # what a data race looks like (you need this for Q5)
./bin/primes_seq          # sequential answer: primes=664579 for N = 10,000,000
```

Read `examples/hello_pthreads.c`. It contains almost every pthread call you need.

### Step 5. Part A: block partition

Open `src/primes_block.c`, complete **TODO 1 to TODO 4**, then build and test:

```bash
make
./bin/primes_block 10000000 4     # must print primes=664579
make test                         # Part B tests still fail at this point; that's expected
```

### Step 6. Part B: dynamic partition

Open `src/primes_dynamic.c`, complete **TODO 1 to TODO 3**, then:

```bash
make
./bin/primes_dynamic 10000000 4 1000
make test                         # now everything must pass: "All tests passed."
make race                         # optional: checks for data races (takes about a minute)
```

### Step 7. Measure speedup and make the plot

```bash
make bench     # runs seq, block and dynamic 3 times each -> results/timings.csv (about 1-2 minutes)
make plot      # -> results/speedup.png, and prints a Markdown table
```

Tips for fair timing:

- Don't run other heavy programs in the Codespace while benchmarking.
- To change the settings: `N=20000000 REPEATS=5 THREADS="1 2 3 4" make bench`

### Step 8. Write the report

Open `report/REPORT.md`, paste your table, and answer **Q1 to Q5**.
The plot appears automatically in the report once `results/speedup.png` exists.

### Step 9. Commit and push (this is how your work gets to GitHub)

Using the **Source Control** panel on the left (branch icon): type a message, click **Commit**, then **Sync Changes**.

Or in the terminal:

```bash
git add -A
git commit -m "HW1 done"
git push
```

Check on github.com that **your repository** shows your code, `results/speedup.png`,
and `report/REPORT.md`.

**See your score:** run the public tests yourself before you push:

```bash
make test
```

The last lines show your **correctness score out of 50** from the public tests,
for example `CORRECTNESS SCORE: 50.0/50`. `All tests passed.` means every public test passed.

`make test` checks your **code only**. Before your final push, check that:

- [ ] `results/timings.csv`, `results/machine.txt` and `results/speedup.png` exist
- [ ] the table from `make plot` is pasted into `report/REPORT.md`
- [ ] every `> Your answer:` in `report/REPORT.md` has an answer

> The final grade also runs **hidden tests** (more values of N, T and CHUNK).
> A correct program passes them too. A program tuned only to pass the public tests may not.

> ⚠️ Work that stays only inside the Codespace is **not** submitted. You must push.

### Step 10. Submit in Google Classroom

Turn in the assignment in Google Classroom with:

1. the link to your repository, for example `https://github.com/yourname/hw1-pthreads-6510500000`
2. your final commit hash. Get it with:

```bash
git rev-parse HEAD
```

**Grading is automatic:** after the deadline, the instructor's grader takes your
**last push before the deadline** (GitHub records the push time on its server)
and runs the full test suite, including hidden tests, on it. Editing the files
in `tests/` does not change your score. Pushes after the deadline are recorded as late.

### Step 11. Stop your Codespace

Codespaces use your free hours while they are running. When you finish, go to
<https://github.com/codespaces>, click **⋯** next to your codespace, then **Stop codespace**.
(It also stops by itself after 30 minutes of inactivity.)

---

## Command cheat sheet

| Command | What it does |
|---|---|
| `make` | Build all programs into `bin/` |
| `make test` | Check correctness against `primes_seq` |
| `make bench` | Time all versions → `results/timings.csv` |
| `make plot` | Speedup plot → `results/speedup.png`, plus a table |
| `make race` | Look for data races with Valgrind Helgrind |
| `./bin/primes_block N T` | Run Part A |
| `./bin/primes_dynamic N T [CHUNK]` | Run Part B |
| `nproc`, `lscpu` | How many CPUs and cores you have |

---

## Grading

| Item | Points |
|---|---:|
| Part A: `primes_block` correct for all tests, uses pthreads properly (auto-graded) | 25 |
| Part B: `primes_dynamic` correct, mutex used correctly, no data races (auto-graded) | 25 |
| Results table and speedup plot (from your own run) | 10 |
| Q1–Q5 answers, explained using your measurements | 35 |
| Code quality: comments, return values checked, memory freed | 5 |
| **Total** | **100** |
| Push limit: each push over 10 before the deadline | −1 |

---

## Academic integrity

The goal of HW1 is for **you** to learn threads, so the grade depends on showing
that you understand your own code:

- **Code-explanation check.** After the deadline, some students are picked for a
  short (about 5-minute) meeting. Some are picked at random, and some because their
  repo shows warning signs (see below). You will be asked to explain parts of your
  code, or make a small change to it on the spot, without AI. If you cannot explain
  your own code, **Parts A and B get 0**.
- **Work in small steps.** Commit after each TODO (for example "TODO 2: split range").
  A whole solution appearing in a single commit is a warning sign.
- **Use your own measurements.** Commit `results/timings.csv`, `results/machine.txt`
  and `results/speedup.png` from **your** run. Your report answers must use these numbers.
- Copying from other students, or submitting AI-written code or answers, gets **0** for HW1.

Stuck? Ask in class or office hours. A partly working program that you understand
is worth much more than a perfect one you can't explain.

---

## Troubleshooting

**`make test` says FAIL with `got=0`.** The TODOs are not finished yet, or `total` is never updated.

**The program never ends.** In Part B, check that `get_chunk()` advances
`next_start` and returns 0 when `next_start >= limit`. Also check that you
**unlock** the mutex on every path.

**The answer is different on every run.** You have a data race. Make sure each
thread writes only to its own `args[i].count`, and that `next_start` is only
read and changed while holding the mutex.

**The speedup is about 2 on a "4-core" Codespace.** Look at `Thread(s) per core`.
If it is 2, you have only 2 physical cores (4 hyper-threads). Explain this in Q4.

**"You have used all your Codespaces hours."** Stop unused codespaces, and work
on your own computer (see Step 3) until the next month.
