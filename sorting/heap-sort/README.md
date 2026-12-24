# Heap Sort

## Problem Statement

Use heap sort to arrange an array of `n` integers in nondecreasing order. Keep all occurrences of repeated values.

## Constraints

| Parameter | Constraint |
|---|---|
| Time limit | 1,000 ms |
| Memory limit | 250,000 KB |

## Input Format

The first integer `n` gives the array size. The next `n` integers are the array elements.

## Output Format

Print the sorted integers on one line, separated by spaces.

## Example

**Input**

```text
6

6 4 7 1 9 -2
```

**Output**

```text
-2 1 4 6 7 9
```

## Solution Approach

A **max-heap** is a binary tree in which each parent is at least as large as either child. The largest value is therefore at the root. The program stores the tree in `numbers`, with the root at index `0` and the children of index `rootIndex` at `2*rootIndex + 1` and `2*rootIndex + 2`.

### Build the heap

`maxBinaryHeap` starts at the last parent and works back to the root. Leaves already satisfy the heap property. By the time `heapify` visits a parent, both child subtrees are heaps.

`heapify` uses `largestIndex` to track the index of the largest value among the parent and its children within `heapSize`. If a child is larger than the parent, the function swaps them. Only the subtree that received the old parent may now violate the heap property. The recursive call repairs that subtree, moving one level down each time until the value fits or reaches a leaf.

### Move each maximum into place

In the example, building the heap brings `9` to the root. The first sorting step moves it to the end of the array.

| Step | Active part of the array | Sorted suffix |
|---|---|---|
| Build the max-heap | `9 6 7 1 4 -2` | Empty |
| Swap the root with the last active element | `-2 6 7 1 4` | `9` |
| Restore the heap | `7 6 -2 1 4` | `9` |

The call `heapify(numbers, 0, i)` excludes index `i`, so the maximum stays in its final position. In the first step, `-2` swaps with `7`, the larger of its two children.

Each iteration places the largest remaining value immediately before the sorted suffix. It is no larger than any value already in that suffix, so the suffix stays sorted. The active part shrinks by one each time. Once only the smallest value remains, the entire array is sorted. Every move is a swap, so all input values are preserved.

## Complexity Analysis

Let `n` be the number of input integers.

| Operation | Worst-case complexity | Reason |
|---|---|---|
| Building the heap | O(n) | At most n/2ʰ nodes can move down h levels. Summing these counts over h ≥ 1 gives at most n moves. |
| One call to `heapify` | O(log n) | The recursion follows one path down the tree. |
| Total time | O(n log n) | After the linear build, up to n − 1 swaps at the root each require one heap repair. Reading and printing take O(n) time. |
| Auxiliary space | O(log n) | The vector is passed by reference. Recursive calls use one stack frame per level. |
| Total space | O(n) | The input vector stores n integers, and the recursion stack uses O(log n) space. |

## Implementation

[View C++ source code](./solution.cpp)

## Source

The problem statement has been adapted from the original Russian text for educational documentation.
