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

## Flowcharts

### Selection sort

```mermaid
flowchart TD
    A(["selection_sort(data, count, before, comparisons)"]) --> B["i = 0"]
    B --> C{"i < count - 1?"}
    C -->|no| K(["return"])
    C -->|yes| D["best = i<br/>j = i + 1"]
    D --> E{"j < count?"}
    E -->|yes| F["comparisons + 1"]
    F --> G{"before(data[j], data[best])?"}
    G -->|yes| H["best = j"]
    G -->|no| I["j = j + 1"]
    H --> I
    I --> E
    E -->|no| J["swap data[i] and data[best] if best is not i<br/>i = i + 1"]
    J --> C
```

### Insertion sort

```mermaid
flowchart TD
    A(["insertion_sort(data, count, before, comparisons)"]) --> B["i = 1"]
    B --> C{"i < count?"}
    C -->|no| J(["return"])
    C -->|yes| D["current = data[i]<br/>j = i"]
    D --> E{"j > 0?"}
    E -->|no| I["data[j] = current<br/>i = i + 1"]
    E -->|yes| F["comparisons + 1"]
    F --> G{"before(current, data[j - 1])?"}
    G -->|no| I
    G -->|yes| H["data[j] = data[j - 1]<br/>j = j - 1"]
    H --> E
    I --> C
```

### Binary search

```mermaid
flowchart TD
    A(["binary_search_name(data, count, name, comparisons)"]) --> B["low = 0<br/>high = count - 1"]
    B --> C{"low <= high?"}
    C -->|no| D(["return -1"])
    C -->|yes| E["mid = low + (high - low) / 2<br/>comparisons + 1"]
    E --> F{"data[mid].name == name?"}
    F -->|yes| G(["return mid"])
    F -->|no| H["comparisons + 1"]
    H --> I{"data[mid].name < name?"}
    I -->|yes| J["low = mid + 1"]
    I -->|no| K["high = mid - 1"]
    J --> C
    K --> C
```
