# GDB log

One dated section per week. Paste the commands you used and the output you saw, then explain what it means in your own words. Pasted output with no explanation earns partial credit at most.

## Week 12 (Lab 12)

### The constructor chain

Commands, in the order you typed them, with one line on what each did:

Backtrace inside `Hangman::Hangman` (paste it):

Backtrace inside `Game::Game` (paste it):

Where `finish` returned to:

Order of destructor breakpoints when the program ended:

Construction order and destruction order, as read from the backtraces:

### What a base pointer shows

`print hangman` (paste it):

`print *g` (paste it):

What is different, and why:

`ptype Hangman` and `ptype g` (paste them):

One sentence on what `ptype Hangman` revealed about inheritance:

## Week 14 (Lab 14)

Each partner writes their own section. Put your name here: Amin Rezaei

### Binary search

Breakpoint, `display low`, `display mid`, `display high`, and the values after three `next` iterations (paste them):

The board had 8 names (ann bob cy dee eve fay gus hal). I sorted by name with option 2, then searched for hal with option 4.

```
(gdb) break binary_search_name
(gdb) run
Breakpoint 1, binary_search_name (data=0x7fffffffcde8, count=8, name="hal", comparisons=@0x7fffffffcc28: 0) at src/sorting.cpp:116
116	  int low = 0;
(gdb) next                        three times, to get inside the loop
(gdb) display low
(gdb) display mid
(gdb) display high
(gdb) next
121	    if (data[mid].name == name) {
1: low = 0
2: mid = 3
3: high = 7
...
121	    if (data[mid].name == name) {
1: low = 4
2: mid = 5
3: high = 7
...
121	    if (data[mid].name == name) {
1: low = 6
2: mid = 6
3: high = 7
...
122	      return mid;
1: low = 7
2: mid = 7
3: high = 7
```

Every pass drops the half that cannot hold the name. Here low moves to mid + 1 each time, so the range goes from 8 entries to 4, 2, 1.

The conditional stop you set (`condition N low > high`) and what it caught:

```
(gdb) break sorting.cpp:131
(gdb) condition 2 low > high
(gdb) continue                    next search: dan, not on the board
Breakpoint 1, binary_search_name (data=0x7fffffffcde8, count=8, name="dan", comparisons=@0x7fffffffcc28: 0) at src/sorting.cpp:116
(gdb) next                        stepped through the three passes
(gdb) continue
Breakpoint 2, binary_search_name (data=0x7fffffffcde8, count=8, name="dan", comparisons=@0x7fffffffcc28: 6) at src/sorting.cpp:131
131	  return -1;
1: low = 3
3: high = 2
```

I first put the condition on the `while` line (118) and it never stopped. gdb puts that breakpoint on the jump into the loop, which runs once, when low is 0 and high is 7. Line 131 is only reached when the range is empty. It caught low = 3 and high = 2: nothing is left to check, so the search returns -1. It did not stop for hal.

Loop iterations you counted versus the comparison count the program reported:

hal: 4 passes, the program reported 7. dan: 3 passes, the program reported 6, the same as `comparisons` in gdb. Each pass makes two comparisons (`==`, then `<`), except the pass that finds the name, which only makes the `==`.

### Insertion sort

The `watch comparisons` stops: the counter and the array position after you skipped the first 50 stops with `ignore`:

Run on `./build/analysis_main`, the random input with n = 100.

```
(gdb) break insertion_sort if count == 100
(gdb) run
(gdb) next
(gdb) watch -l comparisons
Hardware watchpoint 2: -location comparisons
(gdb) ignore 2 50
(gdb) continue

Hardware watchpoint 2: -location comparisons

Old value = 50
New value = 51
insertion_sort (data=0x555555575798, count=100, before=0x55555555acf4 <score_descending(ScoreEntry const&, ScoreEntry const&)>, comparisons=@0x7fffffffd668: 51) at src/sorting.cpp:93
93	      if (!before(current, data[j - 1])) {
(gdb) print i
$1 = 13
(gdb) print j
$2 = 5
(gdb) print data[j - 1].score
$3 = 63
(gdb) print current.score
$4 = 84
```

Plain `watch comparisons` did not stop for me. gdb printed "Watchpoint 2 deleted because the program has left the block in which its expression is valid" and the sort ran to the end. `watch -l comparisons` watches the memory address instead, and that worked. After 50 skipped stops the counter was 51. The sort was inserting element 13 (score 84) and comparing it with the 63 at index 4, so the 63 gets shifted next.

One count you read in the debugger, and the number the program reported:

```
(gdb) delete 2
(gdb) finish
(gdb) print counts[1]
$5 = 2508
```

The table the program printed has 2508 for insertion sort on random input with n = 100, the same number.
