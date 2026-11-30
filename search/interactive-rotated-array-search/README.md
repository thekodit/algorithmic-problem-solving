# Interactive Search in a Rotated Sorted Array

## Problem Statement

An interactor holds a hidden array of `n` distinct integers. The array was originally sorted in ascending order and then cyclically shifted to the right.

For example, the following array is a rotated sorted array:

```text
8 9 10 2 5 6
```

Starting from its smallest element and traversing the array cyclically produces the original sorted sequence:

```text
2 5 6 8 9 10
```

For each of `m` search queries, determine whether a given integer `k` exists in the hidden array.

If the element exists, report its 1-based index. Otherwise, report `-1`.

The array is hidden, and its elements can only be accessed through interactive queries.

## Constraints

| Parameter | Constraint |
|---|---|
| Array size | n ≤ 1,000,000 |
| Number of search queries | m ≤ 100,000 |
| Interactive query limit | 50 per search query |
| Time limit | 1,000 ms |
| Duplicate elements | Not allowed |
| Array order | Cyclically rotated ascending order |

## Interaction Protocol

The program communicates with an interactor instead of reading the entire array directly.

The following commands are supported:

| Command | Description |
|---|---|
| `? i` | Request the value of the element at index `i`. |
| `! i` | Report the index of the target element. |
| `! -1` | Report that the target element does not exist. |

All indices used in communication with the interactor are 1-based.

Each command must end with a newline, and the output buffer must be flushed immediately.

In C++, this can be achieved using `cout.flush()` or `std::endl`.

The final answer must be submitted exactly once for each search query.

## Input Format

Initially, the interactor provides two integers:

- `n` — the number of elements in the hidden array.
- `m` — the number of search queries.

For each search query, the interactor provides an integer `k` representing the target value.

Whenever the program issues a `? i` command, the interactor returns the corresponding array element.

The next target value is provided only after the correct answer to the current search query has been submitted.

## Output Format

To request an array element, print:

```text
? i
```

To report the position of the target element, print:

```text
! i
```

If the target element does not exist, print:

```text
! -1
```

Each command must be printed on a separate line.

## Example

Consider the following hidden array:

```text
8 9 10 2 5 6
```

The target value is `2`.

A possible interaction is shown below:

| Interactor | Program |
|---|---|
| `6 1` | |
| `2` | |
| | `? 2` |
| `9` | |
| | `? 3` |
| `10` | |
| | `? 4` |
| `2` | |
| | `! 4` |

The program correctly reports that the target element is located at index `4`.

The hidden array itself is never provided directly to the program. This example illustrates the interaction protocol rather than the exact execution of the implementation.

## Solution Approach

The solution uses a modified binary search to identify the rotation point, followed by standard binary searches within individual sorted segments.

The rotation point is determined only once during preprocessing and reused for all subsequent search queries.

### 1. Finding the Rotation Point

First, request the value of the first element and store it in `firstValue`.

A rotated sorted array consists of at most two increasing segments:

- The first segment contains elements greater than or equal to `firstValue`.
- The second segment contains elements smaller than `firstValue`.

This property allows binary search to locate the boundary between the two segments.

During each iteration, calculate `pivotMiddle`, request the corresponding element, and store its value in `pivotMiddleValue`.

- If `pivotMiddleValue` is greater than or equal to `firstValue`, move `pivotLeft` to `pivotMiddle + 1`.
- Otherwise, move `pivotRight` to `pivotMiddle - 1`.

After the search terminates:

- `pivotLeft` is the zero-based index of the first element of the second segment, if it exists.
- `pivotRight` is the zero-based index of the last element of the first segment.

If `pivotLeft` equals `arraySize`, the array is already sorted and does not require division into two segments.

### 2. Storing Boundary Values

If the array consists of two sorted segments, request and store the elements at the identified boundary positions:

- `minValue` — the minimum element of the array, located at `pivotLeft`.
- `maxValue` — the maximum element of the array, located at `pivotRight`.

These values are retrieved only once and reused throughout all subsequent search queries.

### 3. Selecting the Search Segment

For each search query, initialize the one-based search interval:

```cpp
int searchLeft = 1;
int searchRight = arraySize;
```

If the array consists of two sorted segments, first compare `target` with the stored boundary values.

- If `target` equals `minValue`, immediately report `pivotLeft + 1`.
- If `target` equals `maxValue`, immediately report `pivotRight + 1`.

Otherwise, select the search segment using the following condition:

```cpp
if (firstValue <= target && target < maxValue) {
    searchRight = pivotRight;
} else {
    searchLeft = pivotLeft + 1;
}
```

If the condition is true, search within the first sorted segment. The maximum element is excluded because it has already been checked.

Otherwise, search within the second sorted segment.

If the array is already sorted, perform binary search over the entire array.

### 4. Performing Binary Search

Perform an iterative binary search within the selected segment.

At each iteration, calculate `searchMiddle`, request the corresponding element from the interactor, and store its value in `currentValue`.

- If `target` equals `currentValue`, report `searchMiddle`, set `found` to `true`, and terminate the search.
- If `target` is smaller than `currentValue`, move `searchRight` to `searchMiddle - 1`.
- If `target` is greater than `currentValue`, move `searchLeft` to `searchMiddle + 1`.

If the search terminates without finding the target, report `-1`.

Since each segment is individually sorted, standard binary search can be applied without repeatedly determining the rotation point.

The algorithm maintains only a constant number of variables and does not require storing the entire array in memory.

## Complexity Analysis

| Operation | Complexity |
|---|---|
| Finding the rotation point | O(log(n + 1)) |
| Retrieving boundary values | O(1) |
| Single search — best case | O(1) |
| Single search — worst case | O(log(n + 1)) |
| Total time | O((m + 1) log(n + 1)) |
| Auxiliary space | O(1) |
| Total space | O(1) |

### Interactive Query Analysis

For the maximum array size of 1,000,000 elements:

| Operation | Maximum element requests |
|---|---:|
| Retrieving the first element | 1 |
| Finding the rotation point | 20 |
| Retrieving boundary values | 2 |
| Searching for a target | 20 |

The first search requires at most 43 element requests and one final answer, remaining within the limit of 50 interactive commands.

Each subsequent search requires at most 20 element requests and one final answer because the rotation point and boundary values have already been determined.

The entire array is never stored in memory. Only a constant number of indices, boundary values, and temporary variables are maintained.

## Implementation

[View C++ source code](./solution.cpp)

## Source

Platform: [CodeHedgehog](https://code.hits.university/)

The problem statement has been adapted for educational documentation.
