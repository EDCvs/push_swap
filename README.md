*This project has been created as part of the 42 curriculum by ichimvis, ataweech.*

# Push_swap

## Description

Push_swap sorts a list of distinct integers using two stacks and the eleven
operations allowed by the subject. It prints an operation sequence to standard
output; the smallest value must finish at the top of stack A, and stack B must
be empty. Input values may be positive or negative.

Values are assigned compact indexes in sorted order. The original integers are
kept in the stack nodes, while indexes make disorder measurement and sorting
groups easier to understand.

This project utilizes:
- Singly linked list data structure for the two stacks.
- Every node contains `value`, `index`, and `next`.
- Stack representation: `top` points to the first node, `size` stores the number of nodes.

## Instructions

### Compilation

From the repository root:

```sh
make
```

This creates the `push_swap` executable. The build uses `-Wall -Wextra -Werror`.

Useful Makefile rules:

```sh
make          # Build push_swap
make clean    # Remove object and library object files
make fclean   # Remove object files and the executable
make re       # Rebuild everything from scratch
```

### Execution

Pass the initial stack values as separate arguments:

```sh
./push_swap 4 67 3 87 23
```

Arguments may also be quoted or supplied as multiple tokens:

```sh
./push_swap "4 67 3" 87 23
```

The first argument is the top of stack `a`. The program prints only Push_swap operations, each on one line, to standard output.

No arguments produces no output:

```sh
./push_swap
```

### Strategy selection

```sh
./push_swap --simple 5 4 3 2 1
./push_swap --medium 9 1 5 3 7
./push_swap --complex 9 1 5 3 7
./push_swap --adaptive 9 1 5 3 7
```

- `--simple` forces the insertion-style `O(n²)` strategy.
- `--medium` forces the chunk-based `O(n√n)` strategy.
- `--complex` forces the radix `O(n log n)` strategy.
- `--adaptive` forces disorder-based selection.
- Omitting a strategy defaults to adaptive mode.

Only one strategy flag may be active. Strategy and benchmark flags may appear together with the integer arguments. Invalid integers, values outside `INT_MIN` to `INT_MAX`, duplicate values, repeated flags, or unknown flags produce:

```text
Error
```

on standard error and the program is terminated.

### Benchmark mode

Add `--bench` to display a benchmark report on standard error:

```sh
./push_swap --bench --adaptive 4 67 3 87 23
```

The report contains:

- The initial disorder, as a percentage with two decimals.
- The selected strategy and its complexity class.
- The total operation count.
- Counts for `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`.

Benchmark information never replaces the operation sequence on standard output.

## Operations

- `sa`, `sb`, `ss`: swap the top two values of A, B, or both.
- `pa`, `pb`: push the top value from B to A, or A to B.
- `ra`, `rb`, `rr`: rotate A, B, or both upward (top moves to bottom).
- `rra`, `rrb`, `rrr`: reverse rotate A, B, or both (bottom moves to top).

## Program flow

This diagram follows the program from its entry point to the printed result.
The strategy branches are the three algorithms explained below; benchmark
details go to standard error and do not mix with the operation list on standard
output.

```mermaid
flowchart TD
  A[Start: read command-line arguments] --> B{Any arguments?}
  B -- No --> C[Exit quietly]
  B -- Yes --> D[Initialize stacks and operation counters]
  D --> E[Parse strategy flags, bench flag, and integers]
  E --> F{Input valid?}
  F -- No --> G[Write Error to stderr and clean up]
  F -- Yes --> H[Assign each value a sorted index]
  H --> I[Measure disorder before any stack operations]
  I --> J{Strategy forced?}
  J -- Yes --> K[Use selected strategy]
  J -- No: adaptive --> L{Disorder range?}
  L -- Below 20% --> M[Simple: select minimums]
  L -- 20% to below 50% --> N[Medium: move index chunks]
  L -- 50% or above --> O[Complex: radix passes over index bits]
  K --> P[Emit allowed operations to stdout]
  M --> P
  N --> P
  O --> P
  P --> Q{--bench supplied?}
  Q -- Yes --> R[Write disorder, strategy, complexity, and counts to stderr]
  Q -- No --> S[Skip benchmark]
  R --> T[Free stacks and exit]
  S --> T
  G --> T
```

  ## Code architecture

  The flow above shows the order of work. This second diagram shows which functions call or support other functions, grouped
  by their source modules. The main entry and sorting dispatch live in
  [src/main.c](src/main.c) and [src/sort.c](src/sort.c); supporting modules cover
  [input parsing](src/parse_input.c), [stack operations](src/stack_moves.c), the
  [sorting strategies](src/sort_chunks.c), and [benchmark reporting](src/benchmark.c).

  ```mermaid
  flowchart LR
    subgraph Main["Entry — src/main.c"]
      main["main()"] --> start["start_program()"]
      main --> run["run_program()"]
    end

    subgraph Input["Input — parse_input.c / parse.c"]
      parse["parse_input()"] --> options["parse_option() / set_strategy()"]
      parse --> argument["parse_argument()"]
      argument --> number["parse_number()"]
      argument --> duplicate["stack_has_value()"]
      argument --> append["stack_add_back()"]
      number --> sign["parse_sign()"]
      number --> range["number_in_range()"]
    end

    subgraph Preparation["Preparation — stack_order.c / disorder.c / strategy.c"]
      indexes["stack_set_indexes()"] --> disorder["measure_disorder()"]
      disorder --> mistakes["count_mistakes()"]
      disorder --> choose["select_strategy()"]
    end

    subgraph Dispatch["Dispatch — sort.c"]
      dispatch["sort_stack()"]
    end

    subgraph Simple["Simple — sort_simple.c / sort_helpers.c"]
      simple["sort_simple()"] --> minimum["bring_min_to_top()"]
      minimum --> minPosition["find_min_position()"]
    end

    subgraph Medium["Medium — sort_chunks.c"]
      medium["sort_medium()"] --> chunkWidth["get_chunk_size()"]
      medium --> chunks["push_chunks_to_b()"]
      medium --> maxBack["push_max_to_a()"]
      chunks --> chunk["push_chunk()"]
      chunk --> pushRank["push_index_to_b()"]
    end

    subgraph Complex["Complex — sort_radix.c"]
      complex["sort_complex()"] --> bitCount["count_bits()"]
      complex --> bitPass["sort_bit()"]
    end

    subgraph Operations["Operations — ops_*.c / stack_moves.c"]
      wrappers["Operation wrappers<br/>op_pa(), op_pb(), op_ra(), op_rr(), ..."]
      primitives["Stack primitives<br/>stack_push(), stack_rotate(),<br/>stack_reverse_rotate(), stack_swap()"]
      emit["emit_operation()"]
      wrappers --> primitives
      wrappers --> emit
    end

    subgraph Reporting["Reporting — stats.c / benchmark.c / output.c"]
      record["record_operation()"] --> operationIndex["operation_index()"]
      bench["print_benchmark()"] --> reportCounts["print_counts()"]
      reportCounts --> reportOne["print_count()"]
      bench --> formatting["write_text() / write_number() /<br/>write_percentage()"]
    end

    start --> parse
    start --> indexes
    run --> disorder
    run --> choose
    run --> dispatch
    run -. if --bench .-> bench
    dispatch --> simple
    dispatch --> medium
    dispatch --> complex
    simple --> wrappers
    chunk --> wrappers
    pushRank --> wrappers
    maxBack --> wrappers
    bitPass --> wrappers
    emit --> record
  ```

## Algorithms and complexity

It helps to think of an index as a small label showing where a value belongs in
the final order. If A starts with `8 3 5`, the sorted values are `3 5 8`, so
their indexes in A are `2 0 1`. The numbers themselves never change; the
indexes are just easier to compare while sorting.

### What “disorder” means

Look at every pair of values from left to right. A pair is a mistake when the
left value is larger than the right value. Disorder is:

`number of mistaken pairs / number of all pairs`

For `8 3 5`, there are three pairs: `(8, 3)`, `(8, 5)`, and `(3, 5)`. The first
two are mistakes, so disorder is `2 / 3`, or about `66.66%`. A sorted stack has
`0%` disorder; a stack in descending order has `100%`. The program measures this
before it prints any operations. The benchmark displays the percentage with two
decimal places.

### What the complexity describes

In this project, complexity means how the **number of printed Push_swap
operations** grows as the input size `n` grows. It does not count how many CPU
instructions the C code uses. For example, `O(n^2)` means that doubling a large
input can make the operation count grow by roughly four times; `O(n log n)`
grows more slowly.

Here, `sqrt(n)` means the square root of `n`, and `ceil(...)` means round up to
the next whole number. For example, `ceil(sqrt(110))` is 11. `log2(n)` describes
how many binary digits are needed for indexes from `0` to `n - 1`.

Every strategy stores the values in the two linked stacks, so stack storage is
`O(n)`. Ranking values and measuring disorder each compare pairs and therefore
take `O(n^2)` C-level comparisons, but those preparation steps do not print
Push_swap operations. The complexity labels below describe the emitted
operation sequence, as the subject requests.

### Simple strategy — `O(n^2)` operations

1. Find the smallest index still in A.
2. Rotate A in the shorter direction until that value reaches the top.
3. Use `pb` to move it to B.
4. Repeat until A is empty, then use `pa` to move the values back.

For indexes `2 0 1`, the first selected index is `0`. It is moved to B, then
`1`, then `2`. B therefore holds `2 1 0`; pushing those values back puts A in
the order `0 1 2`.

Finding and bringing a minimum to the top can take up to a number of rotations
proportional to the current stack size. Doing this for every value gives at
most `n + (n - 1) + ... + 1` such work, which is `O(n^2)`. The pushes add only
`O(n)` more operations. This is easy to follow and is a good choice when the
input is already nearly sorted.

### Medium strategy — `O(n sqrt(n))` operations

This strategy groups nearby indexes into chunks. The chunk width is
`k = ceil(sqrt(n))`; for example, 100 indexes make chunks 10 indexes wide:
`0–9`, `10–19`, and so on. The program takes one chunk at a time from A. It
pushes the chunk's values to B and rotates its lower half toward the bottom.
When both stacks need to rotate together, it can use `rr` to do that in one
operation. This leaves higher chunk values nearer the top of B.

After all chunks have moved, the program repeatedly finds the largest remaining
index in B, rotates it to the top using the shorter direction, and uses `pa`.
Taking the largest first builds A from the top down in ascending order.

There are about `sqrt(n)` chunks. Scanning the remaining A stack for each chunk
costs at most `O(n)` operations, so distribution is bounded by
`O(n * sqrt(n))`. Rotating each chunk's lower half to the bottom leaves its
higher indexes in a band near B's top. After that band is used, the next-largest
values are in the neighboring band, no more than about one chunk width away.
That is at most `O(sqrt(n))` rotations for each of `n` values, so reconstruction
has the same `O(n * sqrt(n))` bound. Stack storage is `O(n)`.

### Complex strategy — `O(n log n)` operations

The complex strategy uses binary radix sort on the indexes. Binary is a way to
write a number using only 0 and 1. For example, index `5` is `101` in binary.
The algorithm looks at one binary digit, or bit, at a time, starting with the
rightmost bit:

1. Visit each value at the top of A.
2. If its current bit is `0`, use `pb` to move it temporarily to B.
3. If its bit is `1`, use `ra` to leave it in A and move it behind the values
   still waiting to be checked.
4. When that pass is done, use `pa` to return B's values to A.
5. Repeat for the next bit to the left.

Each pass groups indexes by the bit being checked while preserving the order
created by earlier passes. The zero-bit values are reversed once when pushed to
B and reversed back when pushed to A, so their relative order is restored.
Indexes from `0` to `n - 1` need at most `ceil(log2(n))` bits, so there are at
most that many passes. A pass handles each value once and pushes some values
back, requiring at most a constant multiple of `n` operations. Therefore the
total is `O(n log n)` operations. Stack storage is `O(n)`.

### Adaptive strategy

The adaptive strategy measures disorder first, then chooses one of the three
methods above:

- Below `20%`: use Simple. Few pairs are out of order, so the straightforward
  minimum-selection approach is appropriate.
- From `20%` to below `50%`: use Medium. Chunking handles partially ordered
  input without doing a full minimum search for every value.
- At `50%` or above: use Complex. Radix sorting has predictable
  `O(n log n)` operation growth even when the input is very scrambled.

These are the subject's required disorder ranges. The selector flags force a
specific strategy; without a selector, the program uses Adaptive. All three
strategies use `O(n)` stack storage.

The `--simple`, `--medium`, and `--complex` options force their respective
strategies for larger inputs. For any strategy flag, inputs of five values or
fewer use one shared small-input routine instead: it sorts two values with one
swap when needed, sorts three with a small decision tree, and for four or five
values moves the minimum one or two values aside before sorting the remaining
three. This avoids doing several full passes when the input is tiny. For larger
inputs, `--adaptive` and the default mode select from the measured disorder,
while the explicit flags force their named strategy.

## Project layout

- `push_swap.h`: stack, strategy, option, and benchmark types.
- `src/parse.c`, `src/parse_input.c`: validate numbers and parse options.
- `src/stack*.c`, `src/ops_*.c`: linked-list stacks and allowed operations.
- `src/sort*.c`: the three sorting strategies and their shared helpers.
- `src/disorder.c`, `src/strategy.c`: disorder measurement and adaptive choice.
- `src/stats.c`, `src/output.c`, `src/benchmark.c`: operation totals and report.

## Learner Contributions

### ichimvis

- Designed the doubly linked-list stack representation and stack lifecycle functions.
- Implemented argument parsing, integer validation, duplicate detection, and option handling.
- Implemented stack operations and benchmark accounting.
- Implemented rank preparation and disorder measurement.
- Implemented adaptive strategy selection.
- Built the Makefile integration and reviewed the project build.
- Wrote and maintained project documentation and testing instructions.

### ataweech

- Reviewed and documented the simple insertion strategy.
- Reviewed the medium chunk-based partitioning strategy.
- Reviewed the complex radix strategy and complexity analysis.
- Participated in test-case planning and edge-case review.
- Reviewed README accuracy and benchmark output behavior.

## Resources and AI use

- The C Programming Language, Brian W. Kernighan and Dennis M. Ritchie.
- The system manual pages for `write`, `malloc`, and `free`.

AI assistance was used to review the subject, help implement and organize the
stack operations and four strategy modes, and prepare test cases and this
documentation. The learners must review the implementation and be able to
explain every algorithm during evaluation.

### AI usage

- **Debugging:** helped identify undefined behavior risks, missing operation wrappers, index bugs, and build/linker failures.
- **Algorithms:** helped compare insertion, chunk, radix, and adaptive strategies and explain their tradeoffs.
- **Best Practice:** consulted when it comes to the best practices of coding, with guardrails of The Norm.
- **README:** used to organize and refine this documentation so it describes the implementation clearly.
