# Binary Search — Element Search





## Problem Statement

Given a sorted array of `n` distinct integers, process `m` independent queries.

For each query containing an integer `k`, determine whether the array contains that value. If it does, return its 1-based index. Otherwise, return `-1`.

Each query must be processed in logarithmic time.

## Constraints

| Parameter          | Constraint      |
| ------------------ | --------------- |
| Array size         | 1 ≤ n ≤ 100,000 |
| Number of queries  | 1 ≤ m ≤ 100,000 |
| Time limit         | 1,000 ms        |
| Duplicate elements | Not allowed     |
| Array order        | Ascending       |

## Input Format

- The first line contains an integer `n`.
- The second line contains `n` sorted integers.
- The third line contains an integer `m`.
- Each of the following `m` lines contains a query value `k`.

## Output Format

For each query, print the 1-based index of the corresponding element or `-1` if the element does not exist.

Print each result on a separate line.

## Example

**Input**

```text
6
1 4 8 12 15 20
4
12
6
1
20
```

**Output**

```text
4
-1
1
6
```

## Solution Approach

The solution uses an iterative binary search algorithm.

For each query, two pointers define the current search interval:

- `left` — the beginning of the interval.
- `right` — the end of the interval.

At each iteration, the algorithm calculates the middle index and compares the corresponding array element with the target value.

1. If the middle element equals the target, return its 1-based index.
2. If the target is smaller, continue searching in the left half.
3. If the target is larger, continue searching in the right half.
4. If the search interval becomes empty, return `-1`.

Since the array is sorted, half of the remaining search interval can be discarded at every unsuccessful comparison.

## Complexity Analysis

| Operation                 | Complexity          |
| ------------------------- | ------------------- |
| Reading the array         | O(n)                |
| Single query — best case  | O(1)                |
| Single query — worst case | O(log n)            |
| Total time                | O(n + m log(n + 1)) |
| Auxiliary space           | O(1)                |
| Total space               | O(n)                |

The iterative implementation requires only a constant number of additional variables. The input array itself requires linear memory.

## Implementation

[View C++ source code](./solution.cpp)

## Source

Platform: [CodeHedgehog](https://code.hits.university/)

The problem statement has been adapted for educational documentation.
