# Merge Sort

## Problem Statement

Implement merge sort to arrange an array of `n` integers in nondecreasing order. Keep every occurrence of each value.

## Constraints

| Parameter | Constraint |
|---|---|
| Time limit | 1,000 ms |
| Memory limit | 250,000 KB |

## Input Format

The first integer `n` is the array size. The next `n` integers are the array elements.

## Output Format

Print the sorted integers on one line, separated by spaces.

## Example

**Input**

```text
7

9 7 -1 3 0 -5 1
```

**Output**

```text
-5 -1 0 1 3 7 9
```

## Solution Approach

`main` reads each `number` into the vector `numbers`, calls `mergeSort(numbers)`, and prints the values in `sortedNumbers`.

`mergeSort` returns an array of length zero or one unchanged because it is already sorted. For a longer array, the function sets `mid = arr.size() / 2` and copies the first `mid` elements into `left` and the rest into `right`. Both halves are smaller than the original array, so the recursive calls eventually reach the base case.

In the example, `mid` is 3. The two recursive calls sort the halves before the final merge.

| Half | Before sorting | After sorting |
|---|---|---|
| `left` | `9 7 -1` | `-1 7 9` |
| `right` | `3 0 -5 1` | `-5 0 1 3` |

In `merge`, `leftIndex` and `rightIndex` point to the first unused element in each sorted half. The smallest remaining value must be one of these two elements. The function writes it to `merged[resultIndex]` and advances both the chosen index and `resultIndex`. On a tie, it takes the value from the right half first.

The first comparison selects `-5` from the right half. `leftIndex` stays in place, so the next comparison is between `-1` and `0`. After taking `-1`, the function takes `0`, `1`, and `3` from the right half. That leaves only `7` and `9` on the left.

Each step extends the sorted result by one element. Once a half is empty, the remaining elements of the other half are already in order and can be copied directly. This uses every element exactly once, so merging two sorted halves produces a sorted copy of the entire array.

## Complexity Analysis

Let `n` be the number of input integers.

| Operation | Worst-case complexity | Reason |
|---|---|---|
| Reading and printing | O(n) | Each integer is read and printed once. |
| Total time | O(n log n) | Splitting and merging take O(n) time across each of O(log n) levels. |
| Recursion stack | O(log n) | Each call roughly halves the array size. |
| Peak auxiliary space | O(n) | The temporary vectors along an active chain of calls have sizes proportional to n, n/2, n/4, and so on. Their sum is O(n). |
| Total space | O(n) | The input, sorted result, temporary vectors, and recursion stack together use O(n) space. |

## Implementation

[View C++ source code](./solution.cpp)

## Source

The problem statement has been adapted from the original Russian text for educational documentation.
