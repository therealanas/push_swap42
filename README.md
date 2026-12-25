*This project has been created as part of the 42 curriculum by ahoumdi, ambename.*

# push_swap

# Description

`push_swap` is a sorting program written in C. It receives a list of distinct integers and prints a sequence of stack operations that sorts them in ascending order.

The program uses two stacks:

- **Stack A** starts with the input values and must finish sorted, with the smallest value at the top.
- **Stack B** starts empty and is used as temporary storage.

The program prints operations only. It does not print the final stack.

The bonus program, `checker`, reads operations from standard input, applies them to the supplied input, and reports whether stack A is sorted and stack B is empty.

## Allowed operations

| Operation | Effect |
|---|---|
| `sa`, `sb`, `ss` | Swap the first two elements of A, B, or both |
| `pa`, `pb` | Push the top element of B to A, or A to B |
| `ra`, `rb`, `rr` | Rotate A, B, or both upward: the top element moves to the bottom |
| `rra`, `rrb`, `rrr` | Reverse-rotate A, B, or both: the bottom element moves to the top |

# instructions
## Requirements and compilation

A Unix-like environment with `cc` and `make` is required. The project uses the C standard library and the `read` and `write` system calls.

```sh
make          # build ./push_swap
make bonus    # build ./checker
make clean    # remove object files
make fclean   # remove object files and both executables
make re       # clean and rebuild the mandatory program
```

The Makefile uses:

```make
-Wall -Wextra -Werror
```

`make re` rebuilds the mandatory target only. To rebuild both programs from scratch:

```sh
make fclean && make && make bonus
```

## Running push_swap

Numbers can be passed as separate arguments or as one quoted argument:

```sh
./push_swap 3 1 2
./push_swap "3 1 2"
ARG="4 67 3 87 23"; ./push_swap $ARG
```
Input validation rejects:

- tokens that are not an optional `+` or `-` followed by at least one digit;
- values outside the range of a 32-bit signed integer;
- duplicate values;
- empty arguments or arguments containing only separators.

Invalid input prints `Error` to standard error and exits with status 1. The program validates the input before sorting, so it does not emit a partial operation sequence for invalid input. With no arguments, `push_swap` exits without output. An already sorted input also produces no operations.

# Team and division of work

ahoumdi worked on the medium (chunk) and complex (radix) sorts, the checker bonus, and this README. ambename worked on the rest of the mandatory part, including parsing, the stack operations, the simple sort, the benchmark output and the Makefile. Both members regularly reviewed and modified each other's code.


## Strategy and benchmark options

The program supports four strategy selections:

| Option | Strategy |
|---|---|
| `--adaptive` | Select a strategy using input size and disorder thresholds |
| `--simple` | Force the simple selection-style strategy |
| `--medium` | Force the chunk strategy |
| `--complex` | Force binary radix sort |

Adaptive mode is the default. One strategy option may be supplied. `--bench` may be used with any strategy and prints statistics to standard error, leaving standard output available for the operation sequence.

Options may appear before or after the numbers:

```sh
./push_swap --medium 5 4 3 2 1
./push_swap 5 4 3 2 1 --bench --medium
```

Example benchmark command:

```sh
./push_swap --bench --medium 5 4 3 2 1 > /dev/null
```

For this input, the current implementation reports 17 operations:

```text
[bench] disorder: 100.00%
[bench] strategy: Medium / O(n√n)
[bench] total_ops: 17
[bench] sa: 0  sb: 0  ss: 0  pa: 5  pb: 5
[bench] ra: 4  rb: 2  rr: 0  rra: 0  rrb: 1  rrr: 0
```


## Running checker

Pipe the operation sequence into `checker` using the same input values:

```sh
ARG="3 2 1"
./push_swap $ARG | ./checker $ARG
```

The checker prints:

- `OK` when A is sorted in ascending order and B is empty;
- `KO` when the operations are valid but the final stacks are not in the required state;
- `Error` to standard error, with a non-zero exit status, for invalid arguments or an invalid operation stream.

The current checker expects each operation to be terminated by a newline. A final operation without a trailing newline is rejected, and an empty line is invalid. For example:

```sh
printf 'sa\n' | ./checker 2 1 3
```

prints `OK`.

An empty operation stream is valid: the checker prints `OK` for an already sorted input and `KO` for an unsorted input.

## Algorithms

### Parsing, validation, and ranks

Each argument is split on spaces and tabs. Each resulting token is checked by `ft_check_number`, converted by `ft_atoi`, checked against the `int` range by `ft_check_range`, and checked for duplicates by `ft_check_duplicate`. Values are stored in a linked list.

Before sorting, `disorder` compares every pair of values. It also assigns each element a rank: the number of input values smaller than that element. Since duplicates are rejected, ranks are unique and range from `0` to `n - 1`.

An inversion is a pair whose earlier element is larger than its later element. Disorder is `0` for sorted input, `1` for reverse-sorted input, and usually near `0.5` for random input. The pairwise calculation takes \(O(n^2)\) comparisons.

The strategies use ranks to identify and order elements rather than relying on the raw values' magnitudes. The simple strategy's final three-element helper compares the values directly. This keeps the main sorting logic independent of the input values' signs and magnitudes.

### Simple — selection-style sort

The simple strategy repeatedly finds the next smallest rank in A, rotates it to the top using the shorter direction, and pushes it to B. It stops when three elements remain, sorts those in place, and pushes the saved elements back from B to A.

The three-element case is handled with at most two operations.

### Medium — chunk sort

The medium strategy divides the rank range into chunks. The chunk width is computed by the `root` helper, which returns the ceiling of the square root of the input size.

The first phase scans A. Values whose ranks fall inside the current chunk are pushed to B; other values are rotated in A. After the full chunks have been processed, any remaining values are pushed to B.

The second phase extracts ranks from largest to smallest. For each rank, the program searches B with `ft_rank_pos`, rotates that element to the top using the shorter direction, and pushes it back to A. Bringing the largest remaining rank back first leaves A in ascending order.

The chunking is intended to keep the number of emitted stack operations around \(O(n\sqrt n)\).

### Complex — binary radix sort

The complex strategy performs a least-significant-bit-first radix sort on the ranks, using base 2.

The number of passes is the number of bits required to represent the largest rank, `n - 1`. During each pass:

1. If the current bit of the top rank is `0`, the element is pushed from A to B.
2. If the bit is `1`, the element is rotated to the bottom of A.
3. After A has been scanned once, all elements in B are pushed back to A.

This preserves the relative order of elements within each bit group. Repeating the process for every bit sorts the ranks.

The number of passes is \(O(\log n)\), and each pass processes the elements with pushes and rotations, giving an \(O(n\log n)\) operation count.

### Adaptive selection

Adaptive mode chooses a strategy using the input size and disorder:

- simple when there are at most five values, or disorder is below `0.2`;
- medium when disorder is below `0.5`;
- complex otherwise.

These are fixed thresholds. They do not account for the full relationship between input size, disorder, and each algorithm's operation count. In particular, random inputs tend to have disorder near `0.5`, so small changes around that boundary can switch between medium and complex. The best strategy can differ by input size; the current adaptive rule is a heuristic, not a guarantee that it selects the lowest-operation strategy.

## Project structure

| Area | Files |
|---|---|
| Entry point and options | `main.c`, `ft_parse_args.c` |
| Parsing and validation | `ft_split.c`, `ft_atoi.c`, `ft_check_number.c`, `ft_check_range.c`, `ft_check_duplicate.c`, `ft_error.c` |
| Stack and memory helpers | `ft_lstnew.c`, `ft_lstadd_back.c`, `ft_free_stack.c`, `ft_free_split.c`, `utils.c` |
| Stack operations | `operations.c` |
| Disorder and rank assignment | `ft_disorder.c` |
| Sorting | `ft_sort.c`, `ft_simple.c`, `ft_medium.c`, `ft_complex.c` |
| Benchmark output | `ft_benchmark.c` |
| Checker | `checker_bonus.c`, `checker_op_bonus.c`, `checker_utils_bonus.c`, `disorder_bonus.c`, `ft_split_bonus.c`, `helper2_bonus.c`, `helper3_bonus.c`, `parse_bonus.c` |

## Resources

- The 42 `push_swap` subject and project brief.
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Bucket sort](https://en.wikipedia.org/wiki/Bucket_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics))

### Use of AI

AI was used to explore new concepts and discuss ideas related to the project. It helped clarify algorithmic approaches and technical concepts during development; the design decisions and implementation were carried out by the team.
