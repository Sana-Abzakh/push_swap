*This project has been created as part of the 42 curriculum by sabzakh and taabdelh.*
# push_swap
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
| Medium (chunk based) | `--medium` | O(n√n) | done |
| Complex (LSD radix sort on ranks) | `--complex` | O(n log n) |done|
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
swap.c push.c         operations (move nodes + print the operation + update the counters)
rotate.c reverse_rotate.c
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
                            
}   t_ps;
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




## Algorithms

- **Simple:** Sorts small stacks in `push_swap` using a selection-sort style approach (`sort_simple`) by repeatedly extracting the smallest value from stack `A`.
In each loop iteration, it checks the current size of stack `A` and finds the position of its minimum element (`get_min` and `get_index`).
`bring_to_top` rotates stack `A` using the shortest direction (`ra` or `rra`) so the minimum value sits at the top.
`do_pb` pushes that minimum element onto stack `B`, shrinking stack `A` until empty and leaving elements in `B` in descending order.
Finally, a second loop pushes everything back onto stack `A` (`do_pa`) so the smallest elements emerge on top in sorted ascending order.


- **Complex:** Sorts large stacks in `push_swap` using binary radix sort (`sort_complex`) after mapping each node's value to its sorted rank (`0` to `size - 1`) via `assign_index`.
`get_max_bits` computes the number of bit passes required to represent the largest index (`size - 1`).
In each bit pass from least to most significant bit, `sort_complex` inspects every element in stack `A`.
Nodes with a `1` at the current bit stay in stack `A` via `ra`, while nodes with a `0` are pushed to stack `B` via `pb`.
At the end of each pass, all elements in stack `B` are pushed back onto stack `A` (`pa`), preserving relative order for the next bit.


- **Medium:** Sorts medium-sized stacks in `push_swap` using a chunk-based algorithm (`sort_medium`) after normalizing elements into sorted indices (`0` to `size - 1`).
`get_chunk_size` calculates a dynamic chunk window scaled from `floor(sqrt(size)) * 2.5` to group values into balanced ranges.
`push_all_chunks` and `push_chunk` scan stack `A`, rotating (`ra`) unmatched elements and pushing (`pb`) values within the active `[start, end]` index range into stack `B`.

`process_nchunk` rotates stack `B` (`rb`) for items below the chunk midpoint to pre-sort smaller values toward the bottom and reduce later moves.
Finally, `push_back_to_a` extracts elements from stack `B` back onto stack `A` in ascending sorted order.
## Performance

Targets from the subject:

| Numbers | Pass | Good | Excellent |
|---|---|---|---|
| 100 | < 2000 | < 1500 | < 700 |
| 500 | < 12000 | < 8000 | < 5500 |


## Testing

```bash
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker_linux $ARG      # expect OK
./push_swap --simple --bench $ARG >/dev/null           # bench only
./push_swap $ARG | wc -l                               # number of operations

# subject style check with 500 numbers
shuf -i 0-9999 -n 500 > args.txt ; ./push_swap $(cat args.txt) | wc -l

# 100 numbers: checker and bench
shuf -i 1-500 -n 100 > args.txt ; ./push_swap --bench $(cat args.txt) | 2> bench.txt | ./checker_linux $(cat args.txt)

# test --simple and complex for the same 50 numbers
shuf -i 1-200 -n 50 > args.txt

./push_swap --bench --simple $(cat args.txt) 2> bench_simple.txt | ./checker_linux $(cat args.txt)
cat bench_simple.txt

./push_swap --bench --complex $(cat args.txt) 2> bench_complex.txt | ./checker_linux $(cat args.txt)
cat bench_complex.txt

```



## Resources

- The 42 push_swap subject.
- Radix sort and selection sort references for the algorithms above.
- AI assistance (Claude) was used to review the code structure and draft documentation. All code was written and tested by the team.