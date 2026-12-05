# Design

## Traces

Scores are sorted highest first (`score_descending`).

### Selection sort

| Pass | Array after the pass | Comparisons so far |
| --- | --- | --- |
| start | 30 90 10 70 50 20 | 0 |
| 1 | 90 30 10 70 50 20 | 5 |
| 2 | 90 70 10 30 50 20 | 9 |
| 3 | 90 70 50 30 10 20 | 12 |
| 4 | 90 70 50 30 10 20 | 14 |
| 5 | 90 70 50 30 20 10 | 15 |

### Insertion sort

| Pass | Array after the pass | Comparisons so far |
| --- | --- | --- |
| start | 30 90 10 70 50 20 | 0 |
| 1 (insert 90) | 90 30 10 70 50 20 | 1 |
| 2 (insert 10) | 90 30 10 70 50 20 | 2 |
| 3 (insert 70) | 90 70 30 10 50 20 | 5 |
| 4 (insert 50) | 90 70 50 30 10 20 | 8 |
| 5 (insert 20) | 90 70 50 30 20 10 | 10 |

### Binary search

Names: ann bob cy dee eve fay gus hal (index 0 to 7).

Looking for fay (present):

| low | high | mid | name at mid | what happens |
| --- | --- | --- | --- | --- |
| 0 | 7 | 3 | dee | dee < fay, low = 4 |
| 4 | 7 | 5 | fay | found, return 5 |

3 comparisons.

Looking for dan (not there):

| low | high | mid | name at mid | what happens |
| --- | --- | --- | --- | --- |
| 0 | 7 | 3 | dee | dee > dan, high = 2 |
| 0 | 2 | 1 | bob | bob < dan, low = 2 |
| 2 | 2 | 2 | cy | cy < dan, low = 3 |

Now low > high, return -1. 6 comparisons.
