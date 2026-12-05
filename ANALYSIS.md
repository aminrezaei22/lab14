# Analysis

Run `./build/analysis_main` and copy the counts here. "Ascending" input is the reverse of the order the sorts want (they sort with `score_descending`); "descending" input is already in order.

## 1. Measured comparisons (27 numbers)

| Input | n | Selection | Insertion | Merge |
| --- | --- | --- | --- | --- |
| random | 10 | 45 | 34 | 22 |
| random | 100 | 4950 | 2508 | 539 |
| random | 1000 | 499500 | 251218 | 8736 |
| ascending | 10 | 45 | 45 | 19 |
| ascending | 100 | 4950 | 4950 | 356 |
| ascending | 1000 | 499500 | 499500 | 5044 |
| descending | 10 | 45 | 9 | 15 |
| descending | 100 | 4950 | 99 | 316 |
| descending | 1000 | 499500 | 999 | 4932 |

## 2. Predicted comparisons

Selection: n(n-1)/2. Insertion: best case and worst case. Merge: n log₂ n.

| Input | n | Selection | Insertion | Merge |
| --- | --- | --- | --- | --- |
| random | 10 | 45 | 9 to 100 | 33 |
| random | 100 | 4950 | 99 to 10000 | 664 |
| random | 1000 | 499500 | 999 to 1000000 | 9966 |
| ascending | 10 | 45 | 100 (worst, n²) | 33 |
| ascending | 100 | 4950 | 10000 | 664 |
| ascending | 1000 | 499500 | 1000000 | 9966 |
| descending | 10 | 45 | 9 (best, n-1) | 33 |
| descending | 100 | 4950 | 99 | 664 |
| descending | 1000 | 499500 | 999 | 9966 |

Where the prediction and the measurement differ, say why:

Selection matches exactly on every input, because it always scans the whole unsorted part.

Insertion matches the best case exactly. The worst case came out as n(n-1)/2 (45, 4950, 499500), about half of n². Element i is only compared with the i elements before it, not with all n, so n² shows the growth but is not the exact count. Random input landed about halfway to the worst case.

Merge is below n log₂ n every time. A merge stops comparing as soon as one half runs out and the rest is copied with no comparisons. On sorted or reversed input one half always runs out first, so the count is about half of the prediction.

## 3. When n grows tenfold

Selection sort: about 100 times more (45, 4950, 499500), whatever the input.

Insertion sort: about 100 times more on random and reversed input (34, 2508, 251218), but only 10 times more when the input is already in order (9, 99, 999).

Merge sort: about 16 to 25 times more (22, 539, 8736). n is 10 times bigger and log₂ n grows a little too.

## 4. Which algorithm?

A leaderboard of 100 entries, and one of one million entries. Say why.

For 100 entries I would use insertion sort. The worst it can do is 4950 comparisons, which is nothing for a computer, and it sorts in place. A leaderboard is also almost in order most of the time, since one new score is added to a sorted list, so it runs close to its best case of 99. For one million entries I would use merge sort. Insertion or selection sort would need about n²/2 = 5 × 10¹¹ comparisons, and merge sort needs about n log₂ n = 2 × 10⁷. At that size the extra array merge sort uses is worth it.
