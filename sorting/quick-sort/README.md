# Quick Sort

## Problem Statement

Use quicksort to arrange an array of `n` integers in nondecreasing order. Keep every occurrence of each value.

## Constraints

| Parameter | Constraint |
|---|---|
| Time limit | 1,000 ms |
| Memory limit | 250,000 KB |

## Input Format

The first integer `n` gives the array size. The next `n` integers are the array elements.

## Output Format

Print the sorted integers on one line, separated by spaces.

## Examples

### Example 1

**Input**

```text
9

9 -3 5 2 6 8 -6 1 3
```

**Output**

```text
-6 -3 1 2 3 5 6 8 9
```

### Example 2

**Input**

```text
7
3 1 3 2 3 5 4
```

**Output**

```text
1 2 3 3 3 4 5
```

## Solution Approach

`quickSort` works on the inclusive range `[left, right]` of the vector `numbers`. A range with fewer than two elements is already sorted.

### Choose the pivot

`quickSort` passes `left`, `(left+right)/2`, and `right` to `indexOfMedian` as `leftIndex`, `middleIndex`, and `rightIndex`. The function compares the values at these three indices. In Example 1, these values are `9`, `6`, and `3`. Their median is `6`, so the function returns its zero-based index, `4`. Then `quickSort` copies `numbers[pivotIndex]` into `pivot` so that swaps cannot change the value used for comparisons.

### Partition the range

The indices `leftBoundary`, `currentIndex`, and `rightBoundary` divide the range into four parts. Values before `leftBoundary` are smaller than the pivot, values from `leftBoundary` up to but excluding `currentIndex` equal it, and values after `rightBoundary` are larger. Only `[currentIndex, rightBoundary]` remains unchecked.

Initially, `leftBoundary = currentIndex = left` and `rightBoundary = right`, so the entire range is unchecked.

| Value at `currentIndex` | Action | Why it works |
|---|---|---|
| Smaller than `pivot` | Swap with `numbers[leftBoundary]`, then advance both `leftBoundary` and `currentIndex`. | The smaller region grows by one. If the indices differ, the value moved to `currentIndex` already equals the pivot. |
| Equal to `pivot` | Advance `currentIndex`. | The value extends the equal region. |
| Greater than `pivot` | Swap with `numbers[rightBoundary]`, then decrement `rightBoundary`. | The larger region grows by one. The incoming value still needs to be checked. |

The first swap in Example 1 illustrates why `currentIndex` stays in place. The code moves `9` to the end and brings `3` to index `0`. The next comparison puts `3` in the smaller region.

Each iteration shrinks the unchecked range by one. When `currentIndex > rightBoundary`, the first partition in each example looks like this.

| Example | Smaller than the pivot | Equal to the pivot | Greater than the pivot |
|---|---|---|---|
| 1 | `3 -3 5 2 1 -6` | `6` | `8 9` |
| 2 | `1 2` | `3 3 3` | `4 5` |

### Sort the outer ranges

`quickSort` recurses on `[left, leftBoundary - 1]` and `[rightBoundary + 1, right]`. In Example 2, all three copies of `3` are already in their final positions. Neither call visits them again.

The pivot comes from the current range, so the equal region always contains at least one element. Both recursive calls therefore work on smaller ranges. Once the outer ranges are sorted, every value on the left is smaller than every value in the middle, and every value on the right is larger. The whole range is sorted, and swaps preserve all input values.

## Complexity Analysis

Let `n` be the array size and `m` the length of the current range. The average case assumes a uniformly random permutation of distinct values.

| Operation | Complexity | Reason |
|---|---|---|
| Reading and printing | O(n) | Each integer is read and printed once. |
| One partition | O(m) | Choosing the median of three takes constant time. Each iteration removes one element from the unchecked range. |
| Total time, all values equal | O(n) | One partition puts every element in the equal region. |
| Total time, average case | O(n log n) | Each element participates in O(log n) partitions on average. |
| Total time, worst case | O(n²) | Repeatedly choosing a pivot near one extreme can leave a range that shrinks by only a constant number of elements per call. |
| Auxiliary space | O(log n) on average, O(n) worst case | The vector is passed by reference. Each active call uses constant space, so the recursion depth determines the extra memory. |
| Total space | O(n) | The input vector stores n integers, and the stack holds at most O(n) calls. |

## Implementation

[View C++ source code](./solution.cpp)

## Source

The problem statement has been adapted from the original Russian text for educational documentation.
