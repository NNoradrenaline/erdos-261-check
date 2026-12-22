# Erdős Problem #261: computer check for every n ≤ 100,000,000

[Erdős Problem #261](https://www.erdosproblems.com/261) asks, among other things, whether for every n ≥ 1 there are t ≥ 2 distinct positive integers a₁, …, aₜ with

n/2ⁿ = a₁/2^a₁ + … + aₜ/2^aₜ.

Example: 4/2⁴ = 5/2⁵ + 6/2⁶.

**Result: this holds for every 1 ≤ n ≤ 100,000,000.**

This is a finite computation. It does **not** prove the statement for all n, and the problem remains open.

> **AI disclosure.** The method, code, proof and text here were produced by an AI model (Claude, by Anthropic) at the repository owner's request. No mathematician has reviewed them. Corrections are welcome: please open an issue.

## Earlier checks we know of

| Source | Range |
|---|---|
| Tengely, Ulas, Zygadło, *J. Number Theory* 217 (2020), [arXiv:2008.01501](https://arxiv.org/abs/2008.01501) | n ≤ 10⁴ |
| [open-math-agents #3193](https://github.com/lefttosolve2/open-math-agents/pull/3193) | n ≤ 10⁵ |
| Yi Yu, [Zenodo 25020963](https://zenodo.org/records/25020963), v3 (abstract: "n ≤ 10⁶") | n ≤ 10⁶ |
| This repository | n ≤ 10⁸ |

We read only the abstract of Yu's v3, and later versions are access-restricted, so a larger check may already exist. Both open-math-agents #3193 and Yu also describe the problem through an orbit. What we did not find elsewhere is the merging sweep below.

## Method

Take n ≥ 3. (For n = 1 and n = 2 both sides are 1/2 = 4/2⁴ + 5/2⁵ + 6/2⁶.)

**1. Every term is larger than n.** a/2^a is strictly decreasing for a ≥ 2, and 1/2 = 2/2². So any a ≤ n contributes at least n/2ⁿ, and a second positive term would overshoot.

**2. Leftovers.** For a finite set S of integers greater than n, and m ≥ n, let

R_m = 2^m · ( n/2ⁿ − Σ_{a∈S, a≤m} a/2^a ).

Then R_n = n, and R_{m+1} = 2R_m − (m+1) if m+1 ∈ S, otherwise 2R_m. All values are integers. S represents n/2ⁿ exactly when R_M = 0 for M = max S.

If S is a representation, R_m = Σ_{a∈S, a>m} a·2^{m−a}. This is at least 0 and strictly less than the full tail Σ_{a>m} a·2^{m−a} = m+2, so 0 ≤ R_m ≤ m+1.

**3. The step is almost always forced.** Put q = m+1 and d = 2R_m. Using q needs d ≥ q. Skipping q needs d ≤ q+1. So:

- d < q: skip, R_q = d.
- d > q+1: use, R_q = d − q.
- d = q: use, R_q = 0. This is a representation with largest term q.
- d = q+1: either use (R_q = 1), or skip (R_q = q+1). After skipping, the next step is forced and gives R_{q+1} = q+1, which is exactly the starting state of the number q+1.

A path that reaches 0 has at least two terms, because n/2ⁿ = a/2^a with a > n ≥ 3 is impossible by step 1.

**4. Merging.** The rule depends on (m, R_m) and not on n. Two starting numbers that reach the same value at the same m have the same future, so they can be tracked as one path. The program sweeps m upwards, adds the state (n, n) when m = n, merges equal states, and records each merge, fork and success. Reading that record backwards gives, for every n, the smallest possible largest term.

Few distinct paths survive at any time, so one sweep handles all n together. The arithmetic is exact 64-bit integer arithmetic.

## Results

- All n ≤ 10⁸: 161 s on one core of a Ryzen 7 7700X, using several GB of memory. See [run-100M.log](run-100M.log).
- The hardest n: n = 1,743,073 is the smallest that needs a term as large as a = 753,950,542.

## Checks

- [check.cpp](check.cpp) is written separately. It follows one n at a time without merging, then tests the resulting list of terms against n/2ⁿ modulo two primes near 2⁶¹ and 10¹⁸. It passed on all 444 sampled n, including sums with over 370 million terms, and rejected three deliberately wrong inputs. This is a sample, not a re-check of all 10⁸ values.
- Results agree with 25,650 values from a slower independent search.
- Applying the rule in open-math-agents #3193 reproduces its published step counts for n = 10 (55,317) and n = 72,287 (587,200).

## Reproduce

```
g++ -O3 -march=native -o coalesce coalesce.cpp
g++ -O3 -march=native -o check check.cpp

./coalesce 1000000 1000000000000 out.txt      # n <= 10^6, about a second
./coalesce 100000000 1000000000000 out.txt    # n <= 10^8, a few minutes; out.txt is about 2 GB
./check < samples.txt                         # re-check 41 sampled n; can take several minutes
```

`open=0` on the last line means every n in the range was solved. Each line of `out.txt` is `n M`, where M is the largest term.
