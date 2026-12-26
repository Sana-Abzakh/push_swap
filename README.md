*This project has been created as part of the 42 curriculum by sabzakh and taabdelh.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a
limited set of operations. It prints the operations it performs on `stdout`,
one per line.

The goal is to sort with as few operations as possible. There are three
algorithms and an **adaptive** mode that picks one from the *disorder* of the
input.

| Strategy | Flag | Operations |
|---|---|---|
| Simple (selection sort) | `--simple` | O(n²) |
| Medium (chunk based) | `--medium` | O(n√n) |
| Complex (stack quicksort) | `--complex` | O(n log n) |
| Adaptive (default) | `--adaptive` | depends on disorder |

## Operations

| Op | Effect |
|---|---|
| `sa` `sb` `ss` | swap the first two elements of a / b / both |
| `pa` | take the top of b and put it on a |
| `pb` | take the top of a and put it on b |
| `ra` `rb` `rr` | rotate a / b / both: first element becomes last |
| `rra` `rrb` `rrr` | reverse rotate: last element becomes first |

## Instructions

### Build

```bash
make         # builds libft and the push_swap executable
make re      # full rebuild
make clean   # removes object files
make fclean  # removes object files, libft.a and push_swap
```

### Usage

```bash
./push_swap [--bench] [--simple|--medium|--complex|--adaptive] <numbers...>
```

Numbers can be separate arguments or a quoted string:

```bash
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"
./push_swap --complex -5 10 -3 7
```

Rules:

- Only integers within the `int` range are accepted. Duplicates are an error.
- On invalid input the program prints `Error` on `stderr` and exits with 1.
- Already sorted input prints no operations.
- Flags go before the numbers. Without a strategy flag, adaptive is used.

### Benchmark mode

`--bench` prints a report on `stderr`, so it never mixes with the operations
on `stdout`. It shows the disorder, the strategy and its complexity, the total
number of operations and the count of each one.

## Algorithms

Every algorithm first replaces values by their rank (`0` to `n - 1`) with
`assign_index`, so negative numbers and large gaps make no difference. Stacks
of size 2 and 3 use `sort_two` and `sort_three`, and sizes 4 and 5 use the
simple algorithm, whatever the flag.

### Simple: selection sort, O(n²)

While more than 3 elements remain in `a`, the smallest one is brought to the
top by the shortest direction (`ra` or `rra`) and pushed to `b`. The last 3
are sorted with `sort_three`, then everything is pushed back with `pa`.

It is short and cheap on small or nearly sorted stacks, but each extraction
can cost up to about `n / 2` rotations.

### Medium: chunks, O(n√n)

Ranks are split into chunks of size `floor(sqrt(n)) * 5 / 2`. For each chunk,
`a` is rotated and matching elements are pushed to `b`. Those in the lower
half of the chunk are rotated to the bottom of `b`, which keeps large values
near the ends.

`push_back_to_a` then repeatedly brings the largest element of `b` to the top
and pushes it to `a`. If the second largest comes first on the way, it is
pushed too and the pair is fixed with `sa`.

About `√n` chunks, each costing about `n` operations, gives O(n√n).

### Complex: quicksort on two stacks, O(n log n)

The segment being sorted holds consecutive ranks, so the pivot is always its
exact median. `quick_a` pushes the smaller half to `b`, restores the order of
`a` with reverse rotations when needed, then recurses on both halves.
`quick_b` does the mirror operation and returns elements to `a`.

Each recursion level costs O(n) operations and halving gives `log n` levels,
so the worst case stays O(n log n). There is no bad-pivot case.

### Adaptive mode

The *disorder* is the number of inverted pairs divided by the total number of
pairs, `n(n - 1) / 2`: 0% is sorted and 100% is reversed.

| Disorder | Strategy |
|---|---|
| below 20% | Simple |
| 20% to below 50% | Medium |
| 50% and above | Complex |

Low disorder often means few elements have to travel far, which keeps
selection sort cheap on nearly sorted input. Known limit: on large inputs with
disorder around 6% to 15% but many elements out of place, Simple uses far more
operations than Medium.

## Performance
Targets from the subject:

| Numbers | Pass | Good | Excellent |
|---|---|---|---|
| 100 | < 2000 | < 1500 | < 700 |
| 500 | < 12000 | < 8000 | < 5500 |

## Project structure

```
push_swap.h          types (t_stack, t_ops, t_ps), constants, prototypes
main.c               main, push_swap, select_strategy, dispatch
parser.c             parse_flags, parse_int
parse_argv.c         process_argv, has_duplicate, error exit
create_stack.c       node and list helpers
disorder.c           disorder
swap.c push.c        swap and push operations
rotate.c             rotate operations
reverse_rotate.c     reverse rotate operations
sort_helpers.c       sort_two, sort_three, is_sorted, assign_index
simple.c             sort_simple, bring_to_top
meduim.c             sort_medium
mhelpers.c           push_back_to_a
complex.c            sort_complex
bench.c              print_bench
bench_helpers.c      print_ops
libft/               our C library
```

### Data structures

Each stack is a linked list of `t_stack` nodes (`value`, `index`, `next`).
`t_ps` holds both stacks, the operation counters (`t_ops`), the requested
strategy (`strat`), the one that actually runs (`picked`) and the `bench`
flag.

### Program flow

```
argv ─► parse_flags ─► process_argv ─► push_swap
                                         ├─ disorder ─► select_strategy
                                         ├─ dispatch (only if not sorted)
                                         └─ print_bench (with --bench)
```

## Testing

```bash
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker_linux $ARG    # expect OK
./push_swap --bench $ARG > /dev/null                 # report only
./push_swap $ARG | wc -l                             # number of operations

shuf -i 0-9999 -n 500 > args.txt
./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_linux $(cat args.txt)
cat bench.txt
```

## Contributions

| Member | Work |
|---|---|
| Sana (`sabzakh`) | parser and input handling, benchmark mode, complex algorithm |
| Tasnim (`taabdelh`) | medium algorithm, stack operations |
| Both | simple algorithm and everything else |

## Resources

- The 42 push_swap subject.
- References on selection sort, chunk sorting and quicksort.
- AI assistance (Claude) was used to review the code and draft documentation.
  All code was written and tested by the team.
