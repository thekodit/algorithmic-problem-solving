# First Occurrence of a Word

## Problem Statement

An array contains `n` words in lexicographic order. The same word may appear more than once.

For each of `m` queries, find the 1-based position of the **first occurrence** of the requested word. If the word is absent, return `-1`.

## Constraints

| Parameter | Constraint |
|---|---|
| Array size | 1 ≤ n ≤ 100,000 |
| Number of queries | 1 ≤ m ≤ 100,000 |
| Time limit | 1,000 ms |
| Memory limit | 250,000 KB |

## Input Format

- The first line contains an integer `n`.
- The second line contains `n` space-separated words in lexicographic order.
- The third line contains an integer `m`.
- Each of the next `m` lines contains one query word. Queries may repeat.

## Output Format

Print one answer per line, in query order. Each answer is the 1-based position of the first matching word, or `-1` if there is no match.

## Examples

### Example 1

**Input**

```text
9
BT EWC HSN IRDY QYUS TMQ U YOG ZE
4
ZE
EWC
АВС
ZE
```

**Output**

```text
9
2
-1
9
```

### Example 2

**Input**

```text
7
ANT BEE BEE BEE CAT DOG DOG
4
BEE
DOG
ANT
COW
```

**Output**

```text
2
6
1
-1
```

## Solution Approach

In Example 2, the middle word is `BEE` at position 4. Returning immediately would miss the first `BEE` at position 2. The binary search keeps the middle word as a candidate and continues looking to its left.

For each query, start with the full array, using zero-based indices `left = 0` and `right = n - 1`. If the target occurs in the array, its first occurrence must stay within `[left, right]`.

While the interval contains more than two words, compare the target with the middle word.

```cpp
if (target <= words[middle]) {
    right = middle;
} else {
    left = middle;
}
```

- If the middle word equals the target, the first match is at `middle` or earlier. If the middle word is greater, every match must be earlier. In both cases, setting `right = middle` preserves the first match.
- If the middle word is smaller than the target, every word up to and including `middle` is too small. The search moves `left` to `middle`, keeping it as the lower boundary.

Each step roughly halves the distance between the boundaries. Once they are adjacent or equal, check `words[left]` first, then `words[right]`. This order selects the earlier match even when both words equal the target. Add one to the matching index for the output, or print `-1` if neither word matches.

## Complexity Analysis

Let `S` be the total length of the array words and `L` the length of the current query, both in bytes. A comparison can examine up to `L` bytes when two words share a long prefix.

| Operation | Worst-case complexity |
|---|---|
| Reading the array | O(S) |
| Word comparisons per query | O(log(n + 1)) |
| Time per query | O(L log(n + 1)) |
| Auxiliary space for the search | O(1) |
| Space including the array and current query | O(S + L) |

The program processes one query at a time. If all query words together contain `Q` bytes, the total running time is O(S + Q log(n + 1)).

## Implementation

[View C++ source code](./solution.cpp)

## Source

The problem statement has been adapted from the original Russian text for educational documentation.
