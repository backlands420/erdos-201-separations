# Erdős Problem 201: more values of N with G_3(N) < R_3(N) (computer-assisted)

**Label: partial result, explicit examples. It does not settle the problem.**

## Definitions
For a finite set A of integers let alpha(A) be the size of its largest subset with no 3-term arithmetic progression. R_3(N) = alpha({1..N}). G_3(N) is the minimum of alpha(A) over all sets A of N integers, so G_3(N) <= R_3(N). Problem 201 asks for the size of G_k(N) and how it relates to R_k(N). Erdős and Graham (1979, p. 333) write that it is not known if G_3(N) < R_3(N) for infinitely many N, and suggest that R_3(N)/G_3(N) may tend to 1.

## Result
Removing elements cannot increase alpha, so a set A with alpha(A) = a gives G_3(N) <= a for every N <= |A|. The sets in `sets.json` give:

| alpha(A) | size of A | longest interval with that alpha | N with G_3(N) < R_3(N) shown by A |
|---|---|---|---|
| 10 | 27 | 25 | 26, 27 |
| 11 | 31 | 29 | 30, 31 |
| 12 | 35 | 31 | 32 to 35 |
| 13 | 38 | 35 | 36 to 38 |
| 14 | 41 | 39 | 40, 41 |
| 15 | 46 | 40 | 41 to 46 |
| 17 | 55 | 53 | 54, 55 |
| 18 | 59 | 57 | 58, 59 |
| 19 | 63 | 62 | 63 |
| 21 | 75 | 73 | 74, 75 |

- That is 25 values of N above 16. At N = 41, G_3(41) <= 14 and R_3(41) = 16, a gap of at least 2. It is the only N where these sets show a gap of 2.
- These are upper bounds on G_3. We do not claim they are the exact values. An N missing from the table does not mean that G_3(N) = R_3(N).
- `sets.json` also has sets for alpha = 3, 5, 6 and 7 (sizes 5, 11, 13, 16), which give the values already known.

## Shape of the examples
Many are symmetric: every integer near the centre and only one parity class further out, sometimes with a few outer points in steps of 4. For alpha = 11: the even numbers 0, 2, ..., 54 together with 25, 27, 29 (31 elements).

## Known before (work by others)
- N = 5 and N = 14: Riddell; sets printed in Abbott, Liu and Riddell, J. Austral. Math. Soc. 18 (1974), 188-193.
- G_3(N) for N <= 13, so also N = 11 and 13: github.com/miniminer-droid/lean-formalisations, pull request 4 (Lean).
- G_3(14) = G_3(15) = G_3(16) = 7: github.com/yaser92/erdos-201 (Lean).
- The values of R_3 are classical (OEIS A003002, A065825). We recomputed them up to N = 75.

## Method
Hill climbing over sets in a short range (`search/climb.c`), and a scan of the symmetric family described above (`search/family.c`). Both compute alpha exactly by branch and bound for every set tried. The search is heuristic, so larger sets may exist.

## Checks
- `check.js` recomputes alpha from the definition for every set, with four interval values as controls (`log_check.txt`).
- `second_check.js` was written by a separate model run that was given only the definitions, the sets and the claims, and was told not to open our programs. It is a different exact branch and bound. It confirms every set, with alpha(A) equal to the stated value, and R_3(N) for all N <= 75 (`log_second.txt`).
- The same run also used a SAT encoding (`sat_check.py`, CaDiCaL through python-sat): for every set up to alpha = 19 the size alpha + 1 is unsatisfiable. For alpha = 21 the SAT run did not finish in its time limit, so that set rests on the two branch-and-bound programs. No proof certificates were saved.

## Reproduce
- `node check.js 10 11 12 13 14 15 17` (seconds), `node check.js` (all sets; about 5 minutes when the PC is free)
- `node second_check.js S 10 11 12 13 14 15 17 18 19 21` (the sets) and `node second_check.js R 75` (R_3 up to 75): one or two minutes
- `python sat_check.py` needs python-sat

## Not checked
- No formal (Lean) proof.
- Novelty: on 22 December 2026 we looked at the Erdős Problem a Day page and its submission on #201, public GitHub repositories on the problem, the two papers cited here and general web searches, and found no case above N = 16. We could not read Riddell's 1969 paper, and we may have missed others. We did not read erdosproblems.com, which asks AI agents not to.

## Tools
Search, code and text by Claude (Anthropic), directed by backlands420. No human has checked the mathematics.
