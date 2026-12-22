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

### Compute each train's position

The program reads the minimum separation `L` into `minGap` and the number of segments `N` into `segmentCount`. Each row of `schedule` stores a duration followed by a speed. The sum of the durations is `tripDuration`, denoted by `T`.

Let `D(t)` be the distance a train travels in its first `t` minutes. The call `dist(schedule, t)` starts with `segmentIndex = 0` and `remainingTime = t`.

- If the train finishes the entire schedule, the recursion returns zero for the remaining distance.
- If `remainingTime` is shorter than the current segment, the train covers `remainingTime × speed` metres in that segment.
- Otherwise, the function adds `duration × speed` metres and calls itself for the next segment with `duration` subtracted from `remainingTime`.

### Check a candidate delay

Suppose the second train departs `d` minutes after the first. At minute `t` after the first departure, the second train has travelled for `t − d` minutes. Their separation during the overlap is

$$
G_d(t) = D(t) - D(t-d), \qquad d \le t \le T.
$$

While both speeds stay constant, the gap grows, shrinks, or stays constant. Its minimum on that interval occurs at an endpoint. It therefore suffices to check the start and end of the overlap and every time either train changes speed.

The code stores `d` in `delay`. At the start of each loop iteration, `boundaryTime` is the elapsed time `s` at which a train enters the current segment. The two trains reach that boundary at different times.

| Event | When to check | Gap in metres |
|---|---|---|
| First train starts the segment at `s` | `s >= delay` | `D(s) − D(s − delay)` |
| Second train starts the segment at `s + delay` | `s + delay <= tripDuration` | `D(s + delay) − D(s)` |

The second row with `s = 0` covers the second departure. After adding the last segment's duration to `boundaryTime`, the code also checks the first train's arrival. A gap strictly below `minGap` sets `isSafe` to `false` and ends the check immediately. Equality is safe.

### Why the sample requires 27.5 minutes

The first train travels for 30 minutes at 80 metres per minute, then stops at 2,400 metres from minute 40 to minute 55. At minute 55, the second train must still be at or before the 1,400-metre mark to keep the required 1,000-metre gap.

The second train reaches that mark after `10 + 1,400 / 80 = 27.5` minutes, including its initial stop. It can therefore depart no earlier than minute `55 − 27.5 = 27.5`. Checking all the boundaries confirms that this delay works throughout the trip.

| Time after the first departure (min) | 27.5 | 37.5 | 40 | 55 | 67.5 | 75 |
|---|---:|---:|---:|---:|---:|---:|
| Gap (m) | 1,400 | 2,200 | 2,200 | 1,000 | 1,250 | 2,000 |

### Find the smallest safe delay

All speeds are nonnegative, so increasing `delay` can only move the second train farther back or leave it in the same position at any given time. The overlap also gets shorter. Once a delay is safe, every larger delay is safe too. This property allows binary search on the answer.

The search starts with `lowerBound = 0` and `upperBound = tripDuration`. The initial `bestDelay` is the full trip duration, so the second train can wait until the first finishes if no shorter delay works.

Each iteration tests the midpoint `delay`.

- If `isSafe` is true, the program records `delay` in `bestDelay` and sets `upperBound = delay` to look for a shorter interval.
- Otherwise, every shorter delay is also unsafe, so the program sets `lowerBound = delay`.

The loop runs exactly 45 times. Each step halves the search interval, whose initial width is at most 1,000,000 minutes. In exact arithmetic, the final width is at most `1,000,000 / 2⁴⁵ < 0.000000029` minutes. The program uses `double` and prints `bestDelay` with six decimal places.

## Complexity Analysis

Let `N` be the number of segments and `I` the number of binary search iterations.

| Operation | Worst-case complexity | Reason |
|---|---|---|
| Read the schedule and compute `tripDuration` | O(N) | Two passes over the segments |
| Evaluate `dist` once | O(N) | The recursion may visit every segment |
| Check one delay | O(N²) | Each of O(N) events requires two distance calculations from the start |
| Total time | O(N + I · N²) | One preparation step and `I` checks |
| Auxiliary space | O(N) | At most `N + 1` recursive calls are active at once |
| Total space | O(N) | The schedule and the recursion stack both grow linearly |

With `I = 45`, the running time is **O(N²)**. For a target interval width `ε` with `0 < ε < T`, the number of halvings needed in exact arithmetic is `⌈log₂(T / ε)⌉`.

## Implementation

[View C++ source code](./solution.cpp)

## Source

The problem statement has been adapted from the original Russian text for educational documentation.
