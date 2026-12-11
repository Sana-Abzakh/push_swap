# push_swap

*This project has been created as part of the 42 curriculum by sabzakh and taabdelh.*

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a
limited set of operations. The program prints the shortest sequence of
operations it can find, one per line, on `stdout`.

The goal is to sort with as few operations as possible. This implementation
has four strategies and an **adaptive** mode that picks one from the
*disorder* of the input.

| Strategy | Flag | Complexity | Status |
|---|---|---|---|
| Simple (selection sort) | `--simple` | O(n²) | done |
| Medium (chunk based) | `--medium` | O(n√n) | not written yet, falls back to simple |
| Complex (LSD radix sort on ranks) | `--complex` | O(n log n) | done, to be optimized |
| Adaptive (default) | `--adaptive` | depends | done |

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
make        # builds libft, ft_printf and the push_swap executable
make re     # full rebuild
make clean  # remove object files
make fclean # remove object files and executables
```

### Usage

```bash
./push_swap [--bench] [--simple|--medium|--complex|--adaptive] <numbers...>
```

Numbers can be separate arguments or a single quoted string:

```bash
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"
./push_swap --complex -5 10 -3 7
```

Rules:

- Only integers within the `int` range. Duplicates are an error.
- On any error the program prints `Error` on `stderr` and exits with 1.
- Already sorted input prints nothing.
- Flags go before the numbers. No strategy flag means adaptive.

### Adaptive mode

The *disorder* is the number of inverted pairs divided by all pairs
(`n(n-1)/2`): 0% sorted, 100% reversed.

```
disorder:  0%          20%           50%            100%
           ├── SIMPLE ──┼── MEDIUM ───┼──── COMPLEX ───┤
```

Stacks of size 2 and 3 always use dedicated small functions.

### Benchmark mode

`--bench` prints a report on `stderr` after sorting, so it never mixes with
the operations on `stdout`:

```
[bench] disorder: 57.54%
[bench] strategy: Adaptive / O(n log n)
[bench] total_ops: 1234
[bench] sa: 0 sb: 0 ss: 0 pa: 100 pb: 100
[bench] ra: 400 rb: 300 rr: 0 rra: 200 rrb: 134 rrr: 0
```

(Example only. Check the exact layout against the subject.)

## Project structure

```
push_swap.h          types (t_stack, t_ops, t_ps), constants, prototypes
main.c               main, push_swap, select_strategy, dispatch
parser.c             parse_flags, parse_int
parse_argv.c         process_argv, has_duplicate, error exit
create_stack.c       node_new, stack_add_back, stack_last, stack_size, free_stack
disorder.c           disorder
swap.c push.c        raw operations (move nodes only)
rotate.c reverse_rotate.c
(do_* wrappers)      print the operation + update the counters
sort_helpers.c       sort_two, sort_three, get_min, get_max
sort_helpers2.c      bring_to_top, get_index, is_sorted
simple.c             sort_simple
complex.c            assign_index, sort_complex (radix)
medium.c             sort_medium (in progress)
bench.c              print_bench and its helpers
bench_helpers.c      print_ops
```

### Data structures

```c
typedef struct s_stack { int value; int index; struct s_stack *next; } t_stack;
typedef struct s_ops   { int sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb, rrr, total; } t_ops;
typedef struct s_ps
{
    t_stack *a;     /* head of stack a                        */
    t_stack *b;     /* head of stack b                        */
    t_ops    ops;   /* counters used by --bench               */
    int      strat; /* what the user asked for                */
    int      picked;/* what actually runs (never adaptive)    */
    int      bench; /* 1 with --bench                         */
    int      size;  /* unused for now                         */
}   t_ps;
```

### Layers

```
main.c        decides WHAT to run (select_strategy, dispatch)
algorithms    simple.c, complex.c, medium.c, sort_helpers.c   (use ONLY do_*)
do_* wrappers print the operation and count it
raw ops       swap.c push.c rotate.c reverse_rotate.c         (move nodes only)
```
### program flow 
```
argv ──► parse_flags ──► process_argv ──► push_swap ──► print_bench (stderr)
         (--flags)        (build stack a)      │
                                               ├─ disorder ──► select_strategy ──► picked
                                               └─ dispatch (only if not sorted)
                                                    ├─ size 2 → sort_two
                                                    ├─ size 3 → sort_three
                                                    └─ else   → sort_simple / sort_medium / sort_complex
                                                                       │
                                                                       ▼
                                                          do_* wrappers ──► stdout (one op per line)
                                                                       │      + ops counters
                                                                       ▼
                                                          raw ops: sa pb ra rra ... (move nodes only)
```


**Rule:** algorithms never call `sa`, `pb`, `ra`... directly. They always call
`do_sa`, `do_pb`, `do_ra`... Otherwise the operation is neither printed nor
counted.

`pa` and `pb` argument order: `pa(&b, &a)` moves from b to a,
`pb(&a, &b)` moves from a to b.

## Algorithms

- **Simple:** repeatedly rotate the smallest element of a to the top
  (shorter direction), `pb` it, then `pa` everything back.
  About n²/8 rotations plus 2n pushes.
- **Complex:** gives every element a rank (`assign_index`), then runs an LSD
  radix sort on the bits of the rank: for each bit, `pb` the elements whose
  bit is 0, `ra` the others, then `pa` everything back.
- **Medium:** planned chunk sort (push by √n sized ranges to b, bring back the
  largest first). Until it exists, `dispatch` falls back to `sort_simple`.

## Performance

Targets from the subject:

| Numbers | Pass | Good | Excellent |
|---|---|---|---|
| 100 | < 2000 | < 1500 | < 700 |
| 500 | < 12000 | < 8000 | < 5500 |

Measured (50 random runs, checker OK every time):

| Algorithm | Numbers | Result |
|---|---|---|
| Simple | 100 | min 1255, avg 1462, max 1671 |
| Simple | 500 | min 30752, avg 32410, max 34903 |
| Complex (radix) | 100 | avg about 1227, max 1656 |

Selection sort cannot reach the 500 targets because it grows as n². Random
input is about 50% disorder, so the adaptive mode uses the complex
strategy. Next step toward "excellent": cost based insertion (push all but
three to b, sort three, insert each element at its cheapest position,
combining `rr` and `rrr`).

## Testing

```bash
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker_linux $ARG      # expect OK
./push_swap --simple --bench $ARG >/dev/null           # bench only
./push_swap $ARG | wc -l                               # number of operations

# subject style check with 500 numbers
shuf -i 0-9999 -n 500 > args.txt ; ./push_swap $(cat args.txt) | wc -l

# 50 random runs of 100 numbers: KO count, min, average, max
for _ in {1..50}; do a=$(shuf -i 0-9999 -n 100); out=$(./push_swap $a); \
n=$(printf '%s\n' "$out" | wc -l); r=$(printf '%s\n' "$out" | ./checker_linux $a); \
echo "$r $n"; done | awk '{s+=$2; if(NR==1||$2<min)min=$2; if(NR==1||$2>max)max=$2; \
if($1!="OK")ko++} END {print "KO:",ko+0,"Min:",min,"Avg:",s/NR,"Max:",max}'

# error cases
./push_swap 1 2 2 ; ./push_swap 1 a 3 ; ./push_swap -5 3 -1
```

## Contributing notes

- Keep the Norm: at most 25 lines per function, 5 functions per file, no
  comments inside functions, aligned struct members.
- Every new `.c` file must be added to `SRCS` in the Makefile, once.
- Only one file may define `main`. Keep old experiments out of the folder.
- Remove commented-out code, test mains, `print_stack` and `<stdio.h>`
  before evaluation.
- Known limits: `sort_three` assumes exactly 3 nodes, `get_min` and `get_max`
  crash on an empty stack, and `stack_add_back(a, node_new(v))` does not check
  for a failed `malloc`.

## Resources

- The 42 push_swap subject.
- Radix sort and selection sort references for the algorithms above.
- AI assistance (Claude) was used to review the code structure and draft documentation. All code was written and tested by the team.