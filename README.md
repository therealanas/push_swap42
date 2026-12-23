*This project has been created as part of the 42 curriculum by ahoumdi, ambename.*

# push_swap

## Description

push_swap is a sorting program written in C. It takes a list of integers as arguments and prints the sequence of operations that sorts them. The program works with two stacks, `a` and `b`. Stack `a` starts with the numbers in the order they were given and must end sorted in ascending order from top to bottom. Stack `b` starts empty and serves as scratch space. The program prints only operations; it never prints the sorted list itself.

The eleven allowed operations are:

| Operation | Effect |
|---|---|
| `sa`, `sb`, `ss` | swap the first two elements of `a`, of `b`, or of both |
| `pa`, `pb` | move the top element of `b` onto `a`, or the top of `a` onto `b` |
| `ra`, `rb`, `rr` | rotate `a`, `b`, or both upward: the top element goes to the bottom |
| `rra`, `rrb`, `rrr` | reverse-rotate `a`, `b`, or both: the bottom element goes to the top |

The goal is a correct sequence that uses as few operations as possible. Searching exhaustively for the shortest sequence becomes impractical as the input grows, so the program uses one of three strategies, named simple, medium and complex. By default it picks one automatically from the size and disorder of the input (the adaptive mode). The strategies are described in the Algorithms section.

The project also includes a bonus program, `checker`. It reads a sequence of operations from standard input, applies it to the given numbers, and reports whether the result is sorted.

## Instructions

### Requirements

A Unix-like system with a C compiler (`cc`) and `make`. The programs use only the C standard library and the `read` and `write` system calls.

### Compilation

```sh
make          # builds ./push_swap
make bonus    # builds ./checker
make clean    # removes object files
make fclean   # removes object files and both binaries
make re       # fclean, then all
```

Both programs are compiled with `-Wall -Wextra -Werror`.

### Running push_swap

Pass the numbers as separate arguments or as one quoted string:

```sh
./push_swap 3 1 2
./push_swap "3 1 2"
ARG="4 67 3 87 23"; ./push_swap $ARG
```

Each line of output is one operation, and an already-sorted input produces no output. Invalid input prints `Error` to standard error and exits with status 1. Input is rejected if a token is not an optional `+` or `-` followed by digits (for example `abc` or `4.2`), if a value is outside the 32-bit integer range, if a value appears twice, if a sign has no digits, or if an argument is empty.

### Strategy and benchmark options

Options start with `--` and may appear anywhere in the arguments. `--adaptive` is the default. `--simple`, `--medium` and `--complex` force a strategy, and only one of them may be given. `--bench` prints statistics to standard error: the disorder of the input, the strategy used, and how many times each operation was performed. Because the statistics go to standard error, they do not interfere with piping the operations into `checker`.

```sh
$ ./push_swap --bench --medium 5 4 3 2 1 > /dev/null
[bench] disorder: 100.00%
[bench] strategy: Medium / O(n sqrt(n))
[bench] total_ops: 14
[bench] sa: 0  sb: 0  ss: 0  pa: 5  pb: 5
[bench] ra: 1  rb: 1  rr: 0  rra: 0  rrb: 2  rrr: 0
```

### Running checker

```sh
ARG="3 2 1"; ./push_swap $ARG | ./checker $ARG
```

`checker` prints `OK` if the operations sort the numbers and stack `b` is empty, and `KO` otherwise. An invalid operation or invalid arguments print `Error` to standard error. For example, `printf 'sa\n' | ./checker 2 1 3` prints `OK`.

## Algorithms

### Parsing and validation

Each argument is split into tokens on whitespace (space, tab, newline, carriage return, vertical tab and form feed), so both argument styles shown above work. Each token is checked in three steps. `ft_check_number` checks its syntax. `ft_atoi` converts it into a `long`, which is wide enough that a value just outside the `int` range can still be recognised, and `ft_check_range` rejects anything outside `INT_MIN` to `INT_MAX`. `ft_check_duplicate` rejects a value that is already in the stack. All input is validated before any operation is printed, so a bad argument never produces a partial result.

### Disorder and ranks

Before sorting, the program compares every pair of values once. The number of inversions (pairs that are out of order) divided by the total number of pairs is the disorder: 0 for a sorted list, 1 for a reversed one, and about 0.5 for a random one. The same pass gives every element its rank, which is the number of values smaller than it, i.e. its 0-based position in sorted order. For each pair the larger value's counter is incremented, so after the pass each counter equals the number of values below it.

All three strategies work on ranks instead of the raw values. The algorithms therefore do not depend on the size or sign of the input numbers, and the bits of a rank can be used directly by the radix sort. The pair comparison costs O(n²), which is about 125,000 comparisons for 500 numbers and is small next to the operation output.

### Simple O(n²) - Selection sort

The simple strategy works in the manner of a selection sort. While more than three elements remain in `a`, it finds the element with the smallest remaining rank, rotates it to the top of `a` in whichever direction is shorter (`ra` or `rra`), and pushes it onto `b` with `pb`. The last three elements are then sorted in place. Each of the six possible orderings of three elements can be fixed with at most two operations. Finally, `pa` moves everything back to `a`. The values went to `b` from smallest to largest, so they come back from largest to smallest and build an ascending stack in `a`.

The cost grows quadratically, because each element may need to be rotated to the top of a stack that is still large. Its advantage is simplicity and low cost on very small inputs. For 4 to 8 random numbers it used the fewest operations of the three strategies, for example 7.3 operations on average for 5 numbers, against 12.9 for medium and 24.8 for complex. That is why the adaptive mode uses it for five numbers or fewer.

### Medium O(n√n) - chunk sort

The medium strategy divides the ranks into consecutive chunks. The chunk size is about the square root of the number of elements (10 for 100 numbers, 22 for 500).

The first phase walks through `a` with `ra`. Whenever the top element belongs to the current chunk, it is pushed to `b` with `pb`. Once a full chunk has moved, the window advances to the next chunk. This continues until the window can no longer advance by a full chunk, and any elements still left in `a` are pushed to `b` as they stand.

The second phase brings the values back in order. It takes the largest remaining rank in `b`, rotates `b` in whichever direction is shorter (`rb` or `rrb`) until that value is on top, and pushes it to `a` with `pa`. Repeating this from the largest rank down leaves `a` sorted, with the smallest value on top.

Each chunk ends up in `b` as a contiguous block, so the second phase only moves values within a small region at a time. There are about √n chunks, and each one needs at most a single pass around `a`, so the first phase costs roughly O(n√n). That matches the label printed by `--bench`. The weakness is that the first phase always rotates forward with `ra` and never uses `rra`, so it can spend more operations than necessary when a value is just behind the window.

### Complex O(n log n) - radix sort

The complex strategy is a least-significant-digit radix sort on the ranks, using base 2. The number of passes equals the number of bits needed to write `n - 1` in binary: 7 for 100 numbers and 9 for 500.

In each pass, every element of `a` is examined from the top. If the current bit of its rank is 0, it is pushed to `b`. If the bit is 1, it is rotated to the bottom of `a`. After one full scan, `a` holds the elements whose bit was 1, in their original relative order, and `b` holds the elements whose bit was 0. Pushing `b` back onto `a` puts the zeros on top, again in their original relative order. Each pass keeps the order of elements that share a bit, which is what makes the radix method correct: after the last pass, the ranks are in ascending order.

The cost of a pass is one operation per element plus one `pa` per zero bit, so the total depends only on the number of elements, not on how they are ordered. Each of the 200 random 100-element inputs in the measurements needed exactly 1,084 operations. The worst case is therefore the same as the average, and the growth is O(n log n). The trade-off is that for smaller inputs the fixed cost is higher than the medium strategy's, as the measurements below show.

### Adaptive strategies

The adaptive mode computes the disorder and chooses a strategy. It uses simple when there are five numbers or fewer, or when the disorder is below 0.2. It uses medium when the disorder is below 0.5, and complex otherwise. The choice for five numbers or fewer agrees with the measurements in the Simple section. For larger inputs, the disorder thresholds do not match the measured costs, because the cheapest strategy also depends on the number of elements. This is described in the Known limitations section.

### Measured performance

The figures below are averages of the operation count from `--bench` over 200 random inputs of distinct integers between 0 and 1,000,000, generated with fixed seeds, so they can be reproduced. A random input has an average disorder of about 0.50.

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| Simple | 1,465 | 32,275 |
| Medium | 809 | 8261 |
| Complex | 1,084 | 6,784 |
| Adaptive | 916 | 6784 |

On random input the crossover between medium and complex falls between 400 and 500 numbers. Medium is cheaper at every size from 100 to 400 that was tested, and complex is cheaper at 500. Adaptive picks medium for about half of the random 100-element inputs and complex for the rest.

## Project structure

| Area | Files |
|---|---|
| Entry point and options | `main.c`, `ft_parse_args.c` |
| Parsing and validation | `ft_split.c`, `ft_atoi.c`, `ft_check_number.c`, `ft_check_range.c`, `ft_check_duplicate.c`, `ft_error.c` |
| Stack and memory helpers | `ft_lstnew.c`, `ft_lstadd_back.c`, `ft_free_stack.c`, `ft_free_split.c`, `utils.c` |
| Stack operations | `operations.c` |
| Disorder and ranks | `ft_disorder.c` |
| Sorting | `ft_sort.c` (dispatcher and adaptive choice), `ft_simple.c`, `ft_medium.c`, `ft_complex.c` |
| Benchmark output | `ft_benchmark.c` |
| Checker (bonus) | `checker_bonus.c`, `checker_op_bonus.c`, `checker_utils_bonus.c`, `disorder_bonus.c`, `ft_split_bonus.c`, `helper2_bonus.c`, `helper3_bonus.c`, `parse_bonus.c` |

The headers are `push_swap.h` for the main program and `checker_bonus.h` for the checker. The checker is built from its own copies of the parsing and helper code (files with the `_bonus` suffix) rather than sharing object files with `push_swap`, so a fix to shared logic has to be made in both places.

## Team and division of work

ahoumdi worked on the medium (chunk) and complex (radix) sorts, the checker bonus, and this README.

ambename worked on the rest of the mandatory part, including parsing, the stack operations, the simple sort, the benchmark output and the Makefile.

 Both members regularly reviewed and modified each other's code.

## Known limitations

The adaptive rule chooses between medium and complex by disorder alone, and it ignores size. On random input the disorder is about 0.5, which sits exactly at the 0.5 threshold, so roughly half of all random inputs are sent to complex. Complex only becomes cheaper than medium on random input between 400 and 500 numbers, so for a random 100-element input it costs about 45% more operations than medium. The simple threshold has a similar problem. At 100 numbers, simple was cheaper than medium only for disorder below about 0.10 in the measurements, yet the rule uses simple up to 0.2. A rule that takes both size and disorder into account would avoid these mismatches.

The medium strategy's first phase rotates only forward, as described above, so it cannot use the shorter direction there.

## Resources

Classic references used for the algorithms and the project:

- The 42 push_swap subject, 42 School, the project brief.
- Radix sort, https://en.wikipedia.org/wiki/Radix_sort (background for the complex strategy).
- Bucket sort, https://en.wikipedia.org/wiki/Bucket_sort (background for the chunking in the medium strategy).
- Selection sort, https://en.wikipedia.org/wiki/Selection_sort (background for the simple strategy).
- Inversion (discrete mathematics), https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics) (the disorder measure).
- GNU Make manual, https://www.gnu.org/software/make/manual/ (the Makefile).
- write(2) manual page, https://man7.org/linux/man-pages/man2/write.2.html (output and error messages).

### Use of AI

AI was used to explore new concepts and discuss ideas related to the project. It helped clarify algorithmic approaches and technical concepts during development; the design decisions and implementation were carried out by the team.
