# Erdős #201: 25 more values of N with G_3(N) < R_3(N)

R_3(N) is the largest size of a subset of {1..N} with no 3-term arithmetic progression. G_3(N) is the size that can be guaranteed inside every set of N integers. Before this, the sources we read give G_3(N) < R_3(N) only for N = 5, 11, 13, 14, 15, 16. This repository gives explicit sets showing it also for

**N = 26, 27, 30 to 38, 40 to 46, 54, 55, 58, 59, 63, 74, 75.**

At N = 41 the gap is at least 2: G_3(41) <= 14 and R_3(41) = 16.

Partial result. Whether G_3(N) < R_3(N) for infinitely many N stays open, and so does whether R_3(N)/G_3(N) tends to 1.

See `RESEARCH.md` for claims, method, checks and limits.

- `sets.json`: the sets
- `check.js`: verifies them from the definition (Node.js, no dependencies)
- `second_check.js`: independent check by a separate model run
- `sat_check.py`: the same run's SAT check (needs python-sat)
- `search/`: the search programs (C)
- `log_*.txt`: outputs

Author handle: backlands420.
