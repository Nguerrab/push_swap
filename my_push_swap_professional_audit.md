# Push_swap — Project Technical Audit

**Project:** `my_push_swap`  
**Reviewed archive:** `my_push_swap-main (2).zip`  
**Review date:** 4 December 2026  
**Scope:** Source structure, Makefile, mandatory implementation, four sorting strategies, Bonus Checker, input parsing, GNL, benchmark output, and project readiness.

> This document reviews only `my_push_swap-main (2).zip`. It is not a comparison with another archive and it is not a replacement for the project README required by the Subject.

---

## 1. Executive Summary

The project has a working foundation. A clean build of both executables succeeds with the Makefile's configured compiler flags. The sorting strategies and Checker also passed the randomized and functional tests described in this report.

However, the project still needs corrections before it can be considered ready for submission.

### Main findings

| Area | Result |
|---|---|
| `make fclean` | PASS |
| `make` | PASS |
| `make bonus` | PASS |
| Compiler flags `-Wall -Wextra -Werror` | PASS |
| Four sorting strategies — randomized tests | PASS in tested cases |
| Bonus Checker — tested operations and examples | PASS |
| GNL — final line without newline | PASS |
| Benchmark float formatting | **ISSUE FOUND** |
| Error-path memory cleanup | **ISSUES FOUND** |
| Makefile `.PHONY` declaration | **INCOMPLETE** |
| Makefile header dependencies | **INCOMPLETE** |
| Root `README.md` | **MISSING** |
| Norminette | Not verified |
| Valgrind / leak checking | Not verified |

### Overall assessment

The project builds and the tested sorting/checking paths behave correctly. The most important remaining work is:

1. Add the required root-level `README.md`.
2. Fix `ft_printf_float()` and its character counter.
3. Improve cleanup on Checker and mandatory error paths.
4. Complete Makefile phony targets and header dependencies.
5. Remove or resolve unused duplicate Bonus source files.
6. Run Norminette and memory-leak checks in an environment where those tools are available.

---

## 2. Project Structure

The archive has a clear separation between the mandatory part, Bonus part, algorithms, helpers, headers, and custom printf implementation.

```text
my_push_swap-main/
├── Makefile
├── algo/
│   ├── chunk_sort.c
│   ├── radix_sort_lsd.c
│   └── select_sort.c
├── bonus/
│   ├── checker_bonus.c
│   ├── checker_U_bonus.c          # not included in B_SRC
│   ├── get_next_line_bonus.c
│   ├── get_next_line_U_bonus.c
│   ├── main_bonus.c
│   ├── main_U_bonus.c
│   ├── main_U3_bonus.c
│   ├── op_stack_bonus.c
│   ├── op_stack_r_bonus.c
│   ├── stack_U_bonus.c
│   └── stack_U2_bonus.c
├── header/
│   ├── ft_printf.h
│   ├── get_next_line_bonus.h
│   ├── push_swap.h
│   └── push_swap_bonus.h
├── main/
│   ├── bench.c
│   ├── disorder.c
│   ├── main.c
│   └── push_swap.c
├── printf/
│   ├── ft_manita.c
│   ├── ft_printf.c
│   ├── ft_printf_char.c
│   ├── ft_printf_float.c
│   ├── ft_printf_nbr.c
│   └── ft_printf_str.c
└── src/
    ├── bench_U.c
    ├── chunk_U.c
    ├── main_U.c
    ├── main_U2.c
    ├── main_U3.c
    ├── op_stack.c
    ├── op_stack_r.c
    ├── small_input_handler.c
    ├── stack_U.c
    └── stack_U2.c
```

The archive also contains a prebuilt `checker_linux` executable. The final evaluation should build the required executable from source using the Makefile. Do not rely on a prebuilt binary as evidence that the submitted source compiles.

---

## 3. Build and Makefile Review

### 3.1 Verified build

The following commands were run from the extracted project directory:

```bash
make fclean
make
make bonus
```

All three commands returned successfully.

The Makefile uses:

```make
CC = cc
FLAGS = -Wall -Wextra -Werror
```

It builds object files and links them into:

- `push_swap` — mandatory executable.
- `checker` — Bonus executable.

### 3.2 Issue: incomplete `.PHONY`

Current declaration:

```make
.PHONY: clean
```

Recommended declaration:

```make
.PHONY: all bonus clean fclean re
```

`all`, `bonus`, `clean`, `fclean`, and `re` are command targets. Declaring them phony prevents a same-named file or directory from making Make incorrectly consider a command target up to date.

### 3.3 Issue: incomplete header dependencies

Current declarations:

```make
$(OBJC): header/push_swap.h
$(B_OBJC): header/push_swap_bonus.h
```

The mandatory code also includes `header/ft_printf.h`. The Bonus code includes `header/get_next_line_bonus.h`.

The Makefile does not list these secondary headers as dependencies. Therefore, changing one of those headers may not trigger recompilation of every object that includes it.

**Recommended correction:** add the relevant header dependencies to the appropriate object files, or use compiler-generated dependency files (`-MMD -MP`) if that approach is compatible with the project requirements and the team's Makefile.

### 3.4 `re` target

Current target:

```make
re: fclean all
```

This rebuilds the mandatory executable. Bonus has its own `bonus` target. This is not automatically an error, but the team should understand that `make re` does not rebuild `checker`.

---

## 4. Subject Compliance — Bonus File Naming

The Subject's **Chapter II — Common Instructions, page 3** states:

> Bonuses must be placed in `_bonus.{c/h}` files, unless the subject specifies otherwise.

The active Bonus files listed in `B_SRC` follow the convention. Examples:

```text
checker_bonus.c
main_bonus.c
main_U_bonus.c
main_U3_bonus.c
op_stack_bonus.c
op_stack_r_bonus.c
stack_U_bonus.c
stack_U2_bonus.c
get_next_line_bonus.c
get_next_line_U_bonus.c
```

The active Bonus headers also follow the convention:

```text
push_swap_bonus.h
get_next_line_bonus.h
```

### Cleanup note

`bonus/checker_U_bonus.c` exists in the archive but is not listed in `B_SRC`. It contains another `ft_substr()` implementation, while `bonus/get_next_line_U_bonus.c` already defines `ft_substr()`.

If `checker_U_bonus.c` is added to the build without resolving the duplicate definition, the linker can report a multiple-definition error.

**Action:** remove the unused file if it is obsolete, or deliberately resolve the duplicate and include it only if it is needed.

The executable should remain named `checker`. The `_bonus` suffix is for Bonus source/header filenames, not the executable name.

---

## 5. Mandatory Program Flow

The mandatory program's high-level flow is:

```mermaid
flowchart TD
    A["main(argc, argv)"] --> B{"argc < 2?"}
    B -- Yes --> C["Return 0"]
    B -- No --> D["Create flags"]
    D --> E["check_flag()"]
    E --> F["Count numeric values"]
    F --> G{"No numbers?"}
    G -- Yes --> H["Error"]
    G -- No --> I["Create controller and stacks"]
    I --> J["check_input()"]
    J --> K["Parse and validate values"]
    K --> L["Calculate disorder"]
    L --> M["push_swap()"]
    M --> N["Select requested strategy"]
    N --> O["Print operations / benchmark"]
    O --> P["Free controller and flags"]
```

Important functions:

| File | Main responsibility |
|---|---|
| `main/main.c` | Entry point, flags, argument counting, input validation |
| `main/push_swap.c` | Strategy selection and sorting dispatch |
| `main/disorder.c` | Calculates disorder ratio |
| `main/bench.c` | Prints benchmark information |
| `src/main_U.c` | Flag handling and related helpers |
| `src/main_U2.c` | Parsing/validation helpers |
| `src/main_U3.c` | Numeric conversion and input helpers |
| `src/stack_U.c` | Stack allocation and core stack helpers |
| `src/stack_U2.c` | Additional stack helpers |
| `src/op_stack.c` | Push and swap operations |
| `src/op_stack_r.c` | Rotate and reverse-rotate operations |
| `src/chunk_U.c` | Ranking, chunk sizing, index and maximum helpers |
| `src/small_input_handler.c` | Small input sorting |
| `src/bench_U.c` | Benchmark counters/helpers |

---

## 6. Stack Representation

The project uses a circular-array stack. Its structure contains:

```c
typedef struct s_stack
{
    int *arr;
    int capacity;
    int head;
    int size;
} t_stack;
```

The logical top is:

```c
arr[head]
```

The logical element at offset `i` is:

```c
arr[(head + i) % capacity]
```

This representation allows rotations to update the head index rather than shifting every element.

### Design observation: `stack_is_sorted()`

In `src/stack_U.c`, `stack_is_sorted()` does more than check whether A is sorted. If it finds an inversion and the stack has fewer than four elements, it calls `small_nbr_sort()` and returns `1`.

That means a function whose name suggests a read-only check can mutate the stack.

This behavior passed the tested inputs, but it couples two responsibilities and makes callers harder to reason about.

**Recommendation:** separate the pure sorted-state check from the small-input sorting operation. Retest all small sizes after making this change.

---

## 7. Sorting Algorithms

The project implements four strategy choices:

- Simple — selection-based sorting.
- Medium — chunk sorting.
- Complex — LSD radix sorting.
- Adaptive — selects a strategy using disorder.

### 7.1 Simple — `algo/select_sort.c`

Main flow:

1. Find the minimum value in A.
2. Calculate the minimum's logical position.
3. Rotate or reverse-rotate A to bring it to the top.
4. Push the minimum to B.
5. Repeat until A is empty.
6. Push values back from B to A.

The tested randomized inputs were sorted correctly.

### 7.2 Medium — `algo/chunk_sort.c`

Main flow:

1. Create a ranking array.
2. Calculate the number and size of chunks.
3. Push values belonging to the current chunk from A to B.
4. Find the maximum value in B.
5. Rotate B to bring that maximum to the top.
6. Push it back to A.
7. Repeat until B is empty.

The tested randomized inputs were sorted correctly.

### 7.3 Complex — `algo/radix_sort_lsd.c`

Main flow:

1. Create ranks for the input values.
2. Determine how many bits are needed for the maximum rank.
3. Process one bit position at a time.
4. Push values with a zero bit to B.
5. Rotate values with a one bit in A.
6. Push all values from B back to A.
7. Continue with the next bit.

The tested randomized inputs were sorted correctly.

### 7.4 Adaptive

The Adaptive strategy selects an algorithm based on the disorder ratio:

| Disorder | Strategy |
|---|---|
| `< 0.2` | Simple |
| `>= 0.2` and `< 0.5` | Medium |
| `>= 0.5` | Complex |

The tested Adaptive inputs were sorted correctly. Ensure the final README explains the thresholds and why these strategies are selected.

---

## 8. Disorder Calculation

File:

```text
main/disorder.c
```

The implementation counts inversion pairs:

- `total_pairs` is the number of possible pairs.
- `mistakes` counts pairs where an earlier value is greater than a later value.
- The returned ratio is:

\[
\text{disorder} = \frac{\text{mistakes}}{\text{total\_pairs}}
\]

For fewer than two values, the function returns zero.

This is a pairwise inversion ratio. Its calculation is \(O(n^2)\), because it examines pairs of values.

---

## 9. Test Results

### 9.1 Randomized correctness

For each of the four strategies, 70 randomized inputs were tested:

- 10 inputs of size 2.
- 10 inputs of size 3.
- 10 inputs of size 4.
- 10 inputs of size 5.
- 10 inputs of size 10.
- 10 inputs of size 50.
- 10 inputs of size 100.

Each generated instruction stream was piped into the project's own Checker.

| Strategy | Tests | Failed tests |
|---|---:|---:|
| `--simple` | 70 | 0 |
| `--medium` | 70 | 0 |
| `--complex` | 70 | 0 |
| `--adaptive` | 70 | 0 |

These results establish that the tested cases passed. They do not prove correctness for every possible input.

### 9.2 End-to-end example

```bash
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker $ARG
```

Expected output:

```text
OK
```

This connection was tested successfully.

---

## 10. Operation Count Measurements

Five random permutations of 500 values were tested for each strategy. The operation count was read from the benchmark output.

| Strategy | Sample 1 | Sample 2 | Sample 3 | Sample 4 | Sample 5 |
|---|---:|---:|---:|---:|---:|
| Simple | 32,601 | 31,943 | 31,277 | 33,351 | 30,008 |
| Medium | 7,943 | 8,352 | 8,005 | 8,033 | 8,130 |
| Complex | 6,784 | 6,784 | 6,784 | 6,784 | 6,784 |
| Adaptive | 6,784 | 8,034 | 8,090 | 8,014 | 8,145 |

### Interpretation

Using the project thresholds previously identified from the Subject:

- 500 values: fewer than 12,000 operations.
- Good reference: fewer than 8,000 operations.
- Excellent reference: fewer than 5,500 operations.

Results:

- **Simple:** failed the 12,000-operation reference in all five samples.
- **Medium:** remained below 12,000 in all samples; some samples were above 8,000.
- **Complex:** remained below 8,000 in all samples; it did not reach 5,500.
- **Adaptive:** remained below 12,000 in all samples; some samples were above 8,000.

The Simple strategy is the main performance weakness at 500 values.

---

## 11. Bonus Checker

### 11.1 Checker flow

```mermaid
flowchart TD
    A["checker(argc, argv)"] --> B{"No arguments?"}
    B -- Yes --> C["Return 0 without output"]
    B -- No --> D["Count input values"]
    D --> E["Allocate Checker stacks"]
    E --> F["Parse and validate argv"]
    F --> G["Read instruction from stdin"]
    G --> H{"Valid operation?"}
    H -- No --> I["Print Error"]
    H -- Yes --> J["Apply operation"]
    J --> K{"More input?"}
    K -- Yes --> G
    K -- No --> L{"A sorted and B empty?"}
    L -- Yes --> M["Print OK"]
    L -- No --> N["Print KO"]
```

### 11.2 Checker components

| File | Responsibility |
|---|---|
| `bonus/main_bonus.c` | Checker entry point and initial stack creation |
| `bonus/main_U_bonus.c` | Input validation, duplicate detection, error and cleanup helpers |
| `bonus/main_U3_bonus.c` | Numeric parsing and integer-range validation |
| `bonus/checker_bonus.c` | Reads and dispatches instructions; checks final state |
| `bonus/op_stack_bonus.c` | Push and swap operations |
| `bonus/op_stack_r_bonus.c` | Rotate and reverse-rotate operations |
| `bonus/stack_U_bonus.c` | Stack allocation, push/pop, sorted-state check |
| `bonus/stack_U2_bonus.c` | Additional stack helpers |
| `bonus/get_next_line_bonus.c` | Reads one line from the instruction stream |
| `bonus/get_next_line_U_bonus.c` | GNL string utilities |

### 11.3 Tested Checker behavior

| Test | Expected | Result |
|---|---|---|
| No arguments | No output | PASS |
| No instructions with unsorted A | `KO` | PASS |
| `sa` on `2 1` | `OK` | PASS |
| `pb` then `pa` on `1 2` | `OK` | PASS |
| Unknown instruction | `Error` on stderr | PASS |
| Instruction with trailing space | `Error` on stderr | PASS |
| Empty instruction line | `Error` on stderr | PASS |
| Final instruction without newline | Correctly processed | PASS |
| Subject valid example | `OK` | PASS |
| Subject invalid-order example | `KO` | PASS |

---

## 12. GNL Review

The Bonus `get_next_line()` implementation was tested with:

- One newline-terminated instruction.
- Multiple instructions.
- Empty input.
- EOF after the final instruction.
- A final instruction without a trailing newline.

The tested cases behaved correctly.

The extraction logic:

1. Finds the first newline or end of buffer.
2. Allocates the returned line.
3. Advances past the newline if present.
4. Allocates the remaining buffer.
5. Frees the previous buffer.
6. Replaces the buffer pointer with the remaining content.

### Remaining concern

When Checker exits early because of an invalid instruction, its error path does not use the normal cleanup flow. This should be addressed together with the Checker cleanup issue below.

---

## 13. Confirmed Defect — `ft_printf_float()`

File:

```text
printf/ft_printf_float.c
```

Current implementation:

```c
int ft_printf_float(float nb, int *c)
{
    int number;
    int poin;

    number = (int)nb;
    poin = (int)((nb - number) * 100);
    (*c) = ft_printf_nbr(number, c);
    (*c) = (*c) + write(2, ".", 1);
    (*c) = (*c) + ft_printf_nbr(poin, c);
    return (1);
}
```

Problems:

1. It does not guarantee exactly two digits after the decimal point.
2. It truncates the fractional part rather than clearly rounding to two decimal places.
3. It does not add a leading zero when the fractional part is below 10.
4. It overwrites the accumulated character count with the return value of `ft_printf_nbr()`.
5. It returns `1` regardless of the number of characters printed.

For example, the output can look like:

```text
100.0%
```

when a two-decimal representation is expected:

```text
100.00%
```

**Required correction:** implement fixed two-decimal formatting, correct rounding, leading-zero handling, and cumulative character counting.

---

## 14. Memory Management Findings

These findings come from source inspection. Valgrind was not available during this review, so they are not presented as measured Valgrind leak reports.

### 14.1 Mandatory `main/main.c`

After `cr_flag()` creates the flag structure, `check_flag()` counts the numeric arguments.

If no numeric values are found:

```c
if (c == 0)
    error();
```

The flag structure is not freed through the project's cleanup helper before the error exit.

Example:

```bash
./push_swap --bench
```

**Action:** use the appropriate cleanup path before exiting.

### 14.2 `src/stack_U.c` — Stack A allocation failure

In `ctr_int()`, if `stack_init(cap)` for stack A fails, the code frees `c` and calls `error()`. The `t_flag *f` passed into the function is not freed on this path.

The Stack B allocation failure path does call `error_and_f(f)` after releasing the already allocated stack A.

**Action:** make the Stack A failure path release all objects it owns, consistently with the Stack B failure path.

### 14.3 `bonus/checker_bonus.c` — Invalid instruction

`stor_op()` calls `cr_error()` directly when an unknown instruction is received.

At that point, the current `op` string and Checker stacks have not been released through the normal cleanup path. The static GNL buffer may also still own allocated memory.

**Recommended design:**

1. Make `stor_op()` return success/failure instead of exiting.
2. On failure, free the current instruction.
3. Release both stacks and the Checker controller.
4. Design a cleanup path for the static GNL buffer.
5. Print `Error\n` to stderr and exit with an error status.

### 14.4 Sorting allocation failures

`chunk_sort()` and `radix_sort()` call `error()` if the ranking allocation fails. Review ownership of the controller, stacks, and flags so those allocations are released before termination.

---

## 15. README Requirement

The archive does not contain a root-level `README.md`.

This is a required project document, not an optional decoration. Create it separately from this audit.

The README should follow the Subject's documentation requirements, including:

- Required first line.
- Project description.
- Compilation and execution instructions.
- Resources used and AI usage explanation.
- Explanation of the algorithms and why they were selected.
- Clear contributions from both team members.

Do not submit this technical audit as the project README.

---

## 16. Recommended Repair Plan

### Priority 0 — Before submission

- [ ] Create the required root-level `README.md`.
- [ ] Fix `ft_printf_float()` formatting and return-count behavior.
- [ ] Fix Checker invalid-instruction cleanup.
- [ ] Fix the mandatory no-numbers cleanup path.
- [ ] Fix the Stack A allocation-failure cleanup path.
- [ ] Rebuild and rerun tests after the changes.

### Priority 1 — Build and source organization

- [ ] Declare `.PHONY: all bonus clean fclean re`.
- [ ] Add complete header dependencies.
- [ ] Remove or resolve `bonus/checker_U_bonus.c`.
- [ ] Remove the prebuilt `checker_linux` binary from the final source archive.
- [ ] Keep the active Bonus source and header names compliant with `_bonus.c` / `_bonus.h`.

### Priority 2 — Quality and verification

- [ ] Separate the sorted-state check from small-input sorting.
- [ ] Investigate Simple strategy performance for 500 values.
- [ ] Run more randomized tests.
- [ ] Test `INT_MIN`, `INT_MAX`, overflow, duplicates, and malformed input.
- [ ] Run Norminette on all mandatory and Bonus files.
- [ ] Run Valgrind or an allowed equivalent on success and error paths.
- [ ] Verify that both team members can explain every algorithm and the Checker.

---

## 17. Final Validation Commands

### Build

```bash
make fclean
make
make bonus
```

### Test the program connection

```bash
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker $ARG
```

Expected:

```text
OK
```

### Test each strategy

```bash
./push_swap --simple 4 67 3 87 23
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23
```

### Test benchmark stream separation

```bash
./push_swap --bench --complex 3 2 1 > operations.txt 2> benchmark.txt
cat operations.txt
cat benchmark.txt
```

Operations should be on stdout; benchmark information should be on stderr.

### Test invalid Checker instructions

```bash
printf 'unknown\n' | ./checker 2 1
printf 'sa \n' | ./checker 2 1
printf '\n' | ./checker 2 1
```

### Test integer boundaries

```bash
./checker 2147483647 -2147483648
./checker 2147483648 0
./checker -2147483649 0
```

### Final tools

```bash
norminette
valgrind --leak-check=full --show-leak-kinds=all ./push_swap --complex 4 67 3 87 23
```

Run these if the tools are installed and permitted in your environment.

---

## 18. Final Verdict

| Component | Verdict |
|---|---|
| Mandatory clean build | PASS |
| Bonus clean build | PASS |
| Tested parsing cases | PASS |
| Tested sorting correctness | PASS |
| Tested Checker behavior | PASS |
| Tested GNL final line without newline | PASS |
| Simple strategy at 500 values | Fails the 12,000-operation reference in tested samples |
| Benchmark float formatter | Needs correction |
| Error-path cleanup | Needs correction |
| Makefile `.PHONY` | Needs correction |
| Makefile header dependencies | Needs correction |
| Required README | Missing |
| Norminette | Not verified |
| Valgrind / leak verification | Not verified |

**Conclusion:** `my_push_swap` has a working implementation and passed the tests described above. It should not yet be labelled submission-ready. Complete the P0 and P1 fixes, add the required README, and perform Norm and memory verification before final delivery.
