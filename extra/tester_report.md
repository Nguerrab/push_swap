
== 2. INVALID INPUT  (must print exactly 'Error\n' on stderr, nothing on stdout, non-zero exit) ==
  [PASS] 50/50 invalid-input cases rejected correctly
  [PASS] no argument -> no output, exit 0, prompt back
  [INFO] tab inside argument '1\t2' - rejected with Error (subject does not define tabs)
  [INFO] tab inside argument '3 2\t1' - rejected with Error (subject does not define tabs)

== 3. VALID INPUT PARSING  (must be accepted and sorted) ==
  [PASS] single number
  [PASS] single 0
  [PASS] single INT_MIN
  [PASS] single INT_MAX
  [PASS] INT_MIN INT_MAX 0
  [PASS] INT_MAX INT_MIN
  [PASS] negatives
  [PASS] INT_MIN+1..
  [PASS] two numbers
  [PASS] 0 and -1
  [PASS] explicit plus sign (+3 2 1)
  [PASS] leading zeros (007 3 -01)
  [PASS] all numbers in ONE quoted argument
  [PASS] several numbers per argument
  [PASS] extra spaces in a quoted argument
  [PASS] -0 as a number
  [PASS] INT_MIN as string
  [PASS] INT_MAX with +
  [PASS] many leading zeros

== 4. EXHAUSTIVE: every permutation of 1..7 in every mode ==
  [PASS] default: all 5913 permutations of n<=7 sorted (worst 33 ops)
  [PASS] simple: all 5913 permutations of n<=7 sorted (worst 26 ops)
  [PASS] medium: all 5913 permutations of n<=7 sorted (worst 25 ops)
  [PASS] complex: all 5913 permutations of n<=7 sorted (worst 33 ops)
  [PASS] adaptive: all 5913 permutations of n<=7 sorted (worst 33 ops)
  [WARN] default tiny-input efficiency: worst n=2 -> 1 op(s) (optimum 1), n=3 -> 2 (optimum 2), n=5 -> 25 (good <= 12) - subject: 'smallest list of operations possible'; hard-code n<=5 for a cheap win
  [WARN] adaptive tiny-input efficiency: worst n=2 -> 1 op(s) (optimum 1), n=3 -> 2 (optimum 2), n=5 -> 25 (good <= 12) - subject: 'smallest list of operations possible'; hard-code n<=5 for a cheap win

== 5. RANDOM INPUTS: correctness for many sizes in every mode ==
  [PASS] default: 90/90 random runs sorted correctly
  [PASS] simple: 90/90 random runs sorted correctly
  [PASS] medium: 90/90 random runs sorted correctly
  [PASS] complex: 90/90 random runs sorted correctly
  [PASS] adaptive: 90/90 random runs sorted correctly

== 6. SPECIAL SHAPES (sorted, reversed, rotated, nearly sorted, extremes ...)  - sorted input must print NOTHING ==
  [PASS] all 335 shape/mode combinations OK (sorted input prints nothing)

== 7. OUTPUT HYGIENE & WASTE (analysis of the instruction streams) ==
  [PASS] output format (one op per line, '\n' only, valid names)
  [PASS] no no-op instructions printed (pa on empty b, ra on 1 element ...)
  [WARN] no cancelling pairs (ra rra, pa pb ...) - wasted pairs: default=65 (0.2%), simple=24 (0.0%), medium=7 (0.0%), complex=157 (0.5%), adaptive=65 (0.2%) -> add a peephole pass that deletes them
  [WARN] combined instructions ss/rr/rrr are used - never emitted in: default, simple, medium, complex, adaptive (adjacent ra+rb / rra+rrb pairs found: default=0, simple=0, medium=0, complex=0, adaptive=0); restructure so both stacks rotate together and emit rr/rrr
  [PASS] stdout carries only operations (n=500), stderr empty

== 8. FLAGS  (--simple --medium --complex --adaptive, position & combinations) ==
  [PASS] --simple accepted and sorts the subject example
  [PASS] --medium accepted and sorts the subject example
  [PASS] --complex accepted and sorts the subject example
  [PASS] --adaptive accepted and sorts the subject example
  [PASS] subject example `./push_swap 2 1 3 6 5 8` sorts (subject shows 15 ops, here 16)
  [PASS] subject example `--adaptive 4 67 3 87 23 | wc -l` (subject: 13) -> 13 ops
  [INFO] flag AFTER the numbers (`1 2 3 --simple`) - rejected with Error
  [INFO] two strategy flags (`--simple --medium ...`) - rejected
  [PASS] `--bench --adaptive N...` (the subject's own example) accepted
  [FAIL] `--adaptive --bench N...` accepted - rc=1 stderr='Error\n'
  [PASS] `--bench N...` alone accepted (default strategy)
  [PASS] --simple works for tiny/sorted inputs ('any selector flag must work regardless of size or disorder')
  [PASS] --medium works for tiny/sorted inputs ('any selector flag must work regardless of size or disorder')
  [PASS] --complex works for tiny/sorted inputs ('any selector flag must work regardless of size or disorder')
  [PASS] --adaptive works for tiny/sorted inputs ('any selector flag must work regardless of size or disorder')

== 9. --bench MODE  (report on stderr only: disorder %, strategy/complexity, total, per-op counts) ==
  [PASS] --bench implemented
  [PASS] stdout identical with and without --bench
  [PASS] nothing on stderr WITHOUT --bench
  [PASS] report contains disorder, strategy, total_ops and all 11 counters
  [PASS] total_ops equals the number of lines on stdout (384)
  [PASS] per-operation counters are exact
  [PASS] disorder % matches (expected 44.97, reported 44.97)
  [PASS] disorder printed with exactly two decimals
  [PASS] --simple -> strategy line names the strategy and its complexity
  [PASS] --medium -> strategy line names the strategy and its complexity
  [PASS] --complex -> strategy line names the strategy and its complexity
  [PASS] --adaptive -> strategy line names the strategy and its complexity
  [FAIL] sorted input + --bench: stdout empty, report says 0 ops - stdout='' total=None
  [PASS] error + --bench: exactly 'Error\n' on stderr (no report)

== 10. PERFORMANCE vs the subject's thresholds (100 numbers: <2000 pass, <1500 good, <700 excellent; 500: <12000 / <8000 / <5500) ==
  [PASS] default n=100  min 723  avg 945  max 1084 | worst-case grade: good, average grade: good
  [WARN] default n=500  min 6784  avg 7518  max 8241 | worst-case grade: pass, average grade: good - evaluator will run several random lists: aim for worst-case <8000
  [INFO] simple n=100  min 1233  avg 1444  max 1601 | worst-case grade: pass, average grade: good
  [WARN] simple n=500  min 29126  avg 32147  max 33643 | worst-case grade: FAIL, average grade: FAIL - this forced strategy alone exceeds the 'pass' limit (acceptable only if the default/adaptive mode does not use it here)
  [INFO] medium n=100  min 711  avg 767  max 833 | worst-case grade: good, average grade: good
  [INFO] medium n=500  min 7881  avg 8100  max 8337 | worst-case grade: pass, average grade: pass
  [INFO] complex n=100  min 1084  avg 1084  max 1084 | worst-case grade: good, average grade: good
  [INFO] complex n=500  min 6784  avg 6784  max 6784 | worst-case grade: good, average grade: good
  [PASS] adaptive n=100  min 731  avg 970  max 1084 | worst-case grade: good, average grade: good
  [WARN] adaptive n=500  min 6784  avg 7625  max 8235 | worst-case grade: pass, average grade: good - evaluator will run several random lists: aim for worst-case <8000

== 11. COMPLEXITY CHECK (empirical exponent of #ops ~ n^k on random input, n = 200..2000) ==
  [PASS] simple: measured exponent 1.98 (O(n^2) expected k~2)  [200:5245, 400:20906, 800:80521, 1600:324424]
  [PASS] medium: measured exponent 1.47 (O(n*sqrt n) expected k~1.5)  [200:2110, 400:5698, 800:16121, 1600:43923, 3200:123503]
  [PASS] complex: measured exponent 1.14 (O(n log n) expected k~1.1)  [200:2468, 400:5536, 800:12272, 1600:26944, 3200:58688]
  [PASS] at n=1000 complex (15068) should not be slower than medium (21923)

== 12. ADAPTIVE MODE: does it pick well for each disorder band?  (<0.2 / 0.2-0.5 / >=0.5) ==
  [PASS] low  [0.00,0.20) n=100: adaptive 425 vs simple 425 / medium 407 / complex 852
  [WARN] low  [0.00,0.20) n=300: adaptive 3665 vs simple 3665 / medium 2594 / complex 4220 - adaptive uses 41% more ops than the best available strategy for this regime: the dispatch/threshold is not helping
  [PASS] mid  [0.20,0.50) n=100: adaptive 710 vs simple 1169 / medium 710 / complex 1084
  [PASS] mid  [0.20,0.50) n=300: adaptive 3640 vs simple 9811 / medium 3640 / complex 4220
  [WARN] high [0.50,1.00] n=100: adaptive 1084 vs simple 1458 / medium 775 / complex 1084 - adaptive uses 40% more ops than the best available strategy for this regime: the dispatch/threshold is not helping
  [PASS] high [0.50,1.00] n=300: adaptive 4220 vs simple 12024 / medium 3830 / complex 4220
  [PASS] low-disorder input reports an O(n^2) strategy in --bench

== 13. MEMORY: valgrind leak check on valid inputs AND on every error path ==
  [PASS] 58/58 runs free all memory with no invalid access

== 14. ROBUSTNESS & SPEED ==
  [PASS] n=1000 default   15068 ops in 0.02s
  [PASS] n=1000 medium    22147 ops in 0.03s
  [PASS] n=1000 complex   15068 ops in 0.02s
  [PASS] n=5000 default  100196 ops in 0.45s
  [PASS] n=5000 medium   239695 ops in 1.08s
  [PASS] n=5000 complex  100196 ops in 0.44s
  [PASS] n=10000 default  215392 ops in 1.79s
  [WARN] n=10000 medium   674024 ops in 5.46s - slow: >3 s (is ranking/ft_index O(n) per lookup? each write() a syscall?)
  [PASS] n=10000 complex  215392 ops in 1.83s
  [PASS] 500 numbers in ONE quoted argument
  [PASS] duplicate of the LAST element in 501 args detected
  [PASS] duplicate in the middle of 500 numbers detected
  [PASS] deterministic output (same input twice)
  [PASS] INT_MAX / INT_MIN mixed with small values (n=100)
  [PASS] works with an empty environment
  [PASS] does not read stdin / does not need a particular cwd
  [PASS] write failure (stdout=/dev/full) does not crash

==============================================================================
SUMMARY
  section      PASS   FAIL   WARN   INFO
  parse           2      0      0      2
  valid          19      0      0      0
  perms           5      0      2      0
  random          5      0      0      0
  shapes          1      0      0      0
  hygiene         3      0      2      0
  flags          12      1      0      2
  bench          13      1      0      0
  perf            2      0      3      5
  scale           4      0      0      0
  adaptive        5      0      2      0
  memory          1      0      0      0
  robust         16      0      1      0

WEAKNESSES TO FIX FIRST (FAIL = breaks the subject)
   1. [flags] `--adaptive --bench N...` accepted
        rc=1 stderr='Error\n'
   2. [bench] sorted input + --bench: stdout empty, report says 0 ops
        stdout='' total=None

WEAKNESSES TO IMPROVE (WARN)
   1. [perms] default tiny-input efficiency: worst n=2 -> 1 op(s) (optimum 1), n=3 -> 2 (optimum 2), n=5 -> 25 (good <= 12)
        subject: 'smallest list of operations possible'; hard-code n<=5 for a cheap win
   2. [perms] adaptive tiny-input efficiency: worst n=2 -> 1 op(s) (optimum 1), n=3 -> 2 (optimum 2), n=5 -> 25 (good <= 12)
        subject: 'smallest list of operations possible'; hard-code n<=5 for a cheap win
   3. [hygiene] no cancelling pairs (ra rra, pa pb ...)
        wasted pairs: default=65 (0.2%), simple=24 (0.0%), medium=7 (0.0%), complex=157 (0.5%), adaptive=65 (0.2%) -> add a peephole pass that deletes them
   4. [hygiene] combined instructions ss/rr/rrr are used
        never emitted in: default, simple, medium, complex, adaptive (adjacent ra+rb / rra+rrb pairs found: default=0, simple=0, medium=0, complex=0, adaptive=0); restructure so both stacks rotate together and emit rr/rrr
   5. [perf] default n=500  min 6784  avg 7518  max 8241 | worst-case grade: pass, average grade: good
        evaluator will run several random lists: aim for worst-case <8000
   6. [perf] simple n=500  min 29126  avg 32147  max 33643 | worst-case grade: FAIL, average grade: FAIL
        this forced strategy alone exceeds the 'pass' limit (acceptable only if the default/adaptive mode does not use it here)
   7. [perf] adaptive n=500  min 6784  avg 7625  max 8235 | worst-case grade: pass, average grade: good
        evaluator will run several random lists: aim for worst-case <8000
   8. [adaptive] low  [0.00,0.20) n=300: adaptive 3665 vs simple 3665 / medium 2594 / complex 4220
        adaptive uses 41% more ops than the best available strategy for this regime: the dispatch/threshold is not helping
   9. [adaptive] high [0.50,1.00] n=100: adaptive 1084 vs simple 1458 / medium 775 / complex 1084
        adaptive uses 40% more ops than the best available strategy for this regime: the dispatch/threshold is not helping
  10. [robust] n=10000 medium   674024 ops in 5.46s
        slow: >3 s (is ranking/ft_index O(n) per lookup? each write() a syscall?)

NOT READY  (2 FAIL, 10 WARN, 109 tests)
elapsed 27.4s
