# Minimum Train Departure Interval

## Problem Statement

Two trains follow the same route and speed schedule. Each train spends `Tᵢ` minutes at a constant speed of `Vᵢ` metres per minute on segment `i`. A speed of zero represents a stop.

Find the smallest delay between departures that keeps the locomotives at least `L` metres apart while both trains are on the route. The delay may be fractional.

## Constraints

| Parameter | Constraint |
|---|---|
| Minimum separation | 100 ≤ L ≤ 1,000 metres |
| Number of segments | 1 ≤ N ≤ 1,000 |
| Segment duration | 1 ≤ Tᵢ ≤ 1,000 minutes |
| Segment speed | 0 ≤ Vᵢ ≤ 1,000 metres per minute |
| Time limit | 1,000 ms |
| Memory limit | 250,000 KB |

## Input Format

- The first line contains two integers `L` and `N`.
- The next `N` pairs of integers give `Tᵢ` and `Vᵢ` in travel order.

## Output Format

Print the minimum delay in minutes with at least three correct digits after the decimal point.

## Example

**Input**

```text
1000 4
10 0
30 80
15 0
20 100
```

**Output**

```text
27.500
```

## Solution Approach

### Measure the gap

Let `D(t)` be the distance a train has travelled `t` minutes after departure. The call `dist(schedule, t)` starts at the first segment. Each recursive call advances `segmentIndex` and subtracts the completed segment's duration from `remainingTime`. Within the final segment of this calculation, the train travels for `remainingTime` minutes at that segment's speed.

For a departure delay `d`, the gap at time `t` after the first departure is

$$
G_d(t) = D(t) - D(t-d), \qquad d \le t \le T,
$$

where `T` is the total trip time stored in `tripDuration`.

In the example, the first train stops at 2,400 metres from minute 40 to minute 55. With a delay of 27.5 minutes, the second train has been on the route for 27.5 minutes when the first train resumes moving. It spent 10 of those minutes stopped, so it has travelled `17.5 × 80 = 1,400` metres. The gap is exactly 1,000 metres. Any shorter delay puts the second train too close at minute 55.

### Check both trains' speed changes

Between consecutive speed changes, both speeds are constant. The gap therefore changes at a constant rate and reaches its minimum at one of the endpoints. Checking only the first train's schedule would miss times when the second train changes speed.

For each segment start `s` stored in `boundaryTime`, the program checks two events for the candidate departure interval `delay`.

- At `t = s`, the first train starts a segment. If `s >= delay`, compare `D(s) - D(s - delay)` with `minGap`.
- At `t = s + delay`, the second train starts that segment. If `s + delay <= tripDuration`, compare `D(s + delay) - D(s)` with `minGap`.

The second check at `s = 0` covers the second departure. The program also checks the first train's arrival at `t = T`. If any gap falls below the required distance `L` stored in `minGap`, it sets `isSafe` to `false` and stops the check.

For the sample delay, the full set of checks confirms that 27.5 minutes is sufficient.

| Time after the first departure (min) | 27.5 | 37.5 | 40 | 55 | 67.5 | 75 |
|---|---:|---:|---:|---:|---:|---:|
| Gap (m) | 1,400 | 2,200 | 2,200 | 1,000 | 1,250 | 2,000 |

### Find the smallest safe delay

All speeds are nonnegative, so `D(t)` never decreases. Increasing the delay leaves the second train at the same position or farther back at each remaining time and shortens the overlap. Once a delay is safe, every larger delay is safe too.

Binary search starts with `lowerBound = 0` and `upperBound = tripDuration`. The program initializes `bestDelay` to the full trip time, which covers the case where the trains cannot share the route. Each iteration tests the midpoint `delay`. A safe delay replaces both `upperBound` and `bestDelay`. An unsafe delay replaces `lowerBound`.

After 45 iterations, the interval width in exact arithmetic is at most `1,000,000 / 2⁴⁵ < 0.000000029` minutes. The program uses `double` and prints `bestDelay` with six decimal places.

## Complexity Analysis

Let `N` be the number of segments and `I` the number of binary search iterations.

| Operation | Worst-case complexity |
|---|---|
| Reading the schedule and summing durations | O(N) |
| One call to `dist` including recursion | O(N) |
| Checking one delay | O(N²) |
| Total time | O(N + I · N²), or O(N²) for 45 iterations |
| Auxiliary space for recursive calls | O(N) |
| Total space including the schedule | O(N) |

Each check visits O(N) events. Each distance calculation starts at the first segment and may traverse the entire schedule. The calls run one at a time, so at most O(N) recursive calls are active at once.

For a target interval width `ε` smaller than `T`, halving the interval takes `⌈log₂(T / ε)⌉` iterations in exact arithmetic.

## Implementation

[View C++ source code](./solution.cpp)

## Source

Platform: [CodeHedgehog](https://code.hits.university/)

The problem statement has been adapted from the original Russian text for educational documentation.
