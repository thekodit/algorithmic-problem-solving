# Fermat's Optimal Path

## Problem Statement

A boy named Fermat needs to travel from his village to a clearing located in a forest. His movement speed depends on the type of terrain.

The following conditions are given:

- The village is located at `(0, 1)`.
- The forest clearing is located at `(1, 0)`.
- The boundary between the field and the forest is represented by the horizontal line `y = a`.
- The movement speed across the field is `Vp`.
- The movement speed through the forest is `Vf`.
- Movement along the boundary is possible at either speed.

Determine the x-coordinate of the point where Fermat should enter the forest to minimize his total travel time.

## Constraints

| Parameter | Constraint |
|---|---|
| Field movement speed | 1 ≤ Vp ≤ 100,000 |
| Forest movement speed | 1 ≤ Vf ≤ 100,000 |
| Boundary coordinate | 0 ≤ a ≤ 1 |
| Output precision | At least 8 decimal places |
| Time limit | 1,000 ms |

## Input Format

- The first line contains two positive integers, `Vp` and `Vf`, representing the movement speeds across the field and through the forest.
- The second line contains a real number `a`, representing the y-coordinate of the boundary.

## Output Format

Print a single real number representing the x-coordinate of the optimal forest entry point.

The result must be printed with at least eight digits after the decimal point.

## Examples

### Example 1

**Input**

```text
5 3
0.4
```

**Output**

```text
0.783310604
```

### Example 2

**Input**

```text
5 5
0.5
```

**Output**

```text
0.500000000
```

## Solution Approach

The solution uses iterative ternary search to minimize the total travel time.

### 1. Constructing the Travel Time Function

The input values are stored in three variables:

- `fieldSpeed` — the movement speed across the field.
- `forestSpeed` — the movement speed through the forest.
- `boundaryY` — the y-coordinate of the boundary between the field and the forest.

Let `(x, boundaryY)` be the point where Fermat crosses the boundary.

The total path consists of two straight-line segments:

- From the village `(0, 1)` to the boundary point.
- From the boundary point to the forest clearing `(1, 0)`.

Using the Euclidean distance formula, the distance travelled across the field is:

$$
l_1 = \sqrt{x^2+(a-1)^2}
$$

The distance travelled through the forest is:

$$
l_2 = \sqrt{(1-x)^2+a^2}
$$

Since travel time is equal to distance divided by speed, the total travel time is:

$$
T(x) = \frac{\sqrt{x^2+(a-1)^2}}{V_p} + \frac{\sqrt{(1-x)^2+a^2}}{V_f}
$$

The function `calculateTravelTime(x)` implements this mathematical model:

```cpp
long double calculateTravelTime(long double x) {
    long double fieldDistance = sqrt(
        x * x + (boundaryY - 1) * (boundaryY - 1)
    );

    long double forestDistance = sqrt(
        (1 - x) * (1 - x) + boundaryY * boundaryY
    );

    return fieldDistance / fieldSpeed
         + forestDistance / forestSpeed;
}
```

The variables `fieldDistance` and `forestDistance` represent the lengths of the corresponding path segments.

### 2. Defining the Search Interval

The optimal crossing point lies within the interval `[0, 1]`.

Any crossing point outside this interval would increase the lengths of both path segments compared with the nearest endpoint of the interval.

The travel time function is strictly convex on `[0, 1]` and has a unique minimum. Therefore, ternary search can be used to find the optimal crossing point.

The search interval is defined by two variables:

```cpp
long double left = 0, right = 1;
```

### 3. Performing Ternary Search

At each iteration, divide the current search interval into three equal parts by calculating two intermediate points:

```cpp
long double firstThird = left + (right - left) / 3;
long double secondThird = right - (right - left) / 3;
```

Evaluate the total travel time at both points using the `calculateTravelTime` function:

```cpp
long double firstTime = calculateTravelTime(firstThird);
long double secondTime = calculateTravelTime(secondThird);
```

Compare the obtained values:

```cpp
if (firstTime < secondTime) {
    right = secondThird;
} else {
    left = firstThird;
}
```

- If `firstTime` is smaller than `secondTime`, discard the rightmost third of the search interval.
- Otherwise, discard the leftmost third of the search interval.

At each iteration, the search interval is reduced to two-thirds of its previous length while retaining the minimum of the function in exact arithmetic.

The implementation performs 300 iterations to approximate the optimal boundary crossing point.

### 4. Returning the Result

After completing the ternary search, the variable `left` contains an approximation of the optimal x-coordinate.

The result is printed using:

```cpp
cout << fixed << setprecision(8) << left;
```

The implementation uses the `long double` data type for floating-point calculations and outputs the result with eight decimal places.

## Complexity Analysis

Let `I` be the number of ternary search iterations and `ε` be the desired search interval width.

| Operation | Complexity |
|---|---|
| Travel time evaluation | O(1) |
| Single ternary search iteration | O(1) |
| Total time | O(I) |
| Precision-dependent time | O(log(1/ε)) |
| Auxiliary space | O(1) |

In exact arithmetic, after `I` iterations, the search interval length becomes:

$$
right-left = \left(\frac{2}{3}\right)^I
$$

Since the implementation performs a fixed number of 300 iterations, its time complexity is O(1) with respect to the input values.

The algorithm maintains only a constant number of variables and does not require any additional data structures.

## Implementation

[View C++ source code](./solution.cpp)

## Source

Platform: [CodeHedgehog](https://code.hits.university/)

The problem statement has been adapted for educational documentation.
