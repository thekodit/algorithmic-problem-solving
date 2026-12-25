# Algorithmic Problem Solving

A curated collection of algorithmic problems and solutions in C++.

This repository documents my learning journey in algorithms, data structures, and computational complexity, with a focus on efficient problem solving and readable code.

## Repository Overview

Each problem contains:

- An adapted problem statement.
- Input and output specifications.
- Examples.
- A C++ implementation.
- An explanation of the solution approach.
- Time and space complexity analysis.

## Problem Catalog

Solutions are organized by algorithmic topic rather than by platform.

| Category | Problems |
|---|---:|
| [Search](#search) | 5 |
| [Sorting](#sorting) | 3 |
| **Total** | **8** |

### Search

| Problem | Algorithm | Time | Auxiliary space |
|---|---|---|---|
| [Binary Search — Element Search](./search/binary-search/) | Binary Search | O(log n) per query | O(1) |
| [First Occurrence of a Word](./search/first-word-occurrence/) | Binary Search | O(L log(n + 1)) per query | O(1) |
| [Minimum Train Departure Interval](./search/minimum-train-interval/) | Binary Search on the Answer | O(N²) | O(N) |
| [Interactive Search in a Rotated Sorted Array](./search/interactive-rotated-array-search/) | Modified Binary Search | O(log n) per query | O(1) |
| [Fermat's Optimal Path](./search/fermats-optimal-path/) | Ternary Search | O(log(1/ε)) | O(1) |

The listed query complexities exclude one-time preprocessing. For word searches, `L` is the query length in bytes. Auxiliary space excludes the input words and the current query.

### Sorting

| Problem | Algorithm | Time | Auxiliary space |
|---|---|---|---|
| [Heap Sort](./sorting/heap-sort/) | Heap Sort | O(n log n) | O(log n) |
| [Merge Sort](./sorting/merge-sort/) | Merge Sort | O(n log n) | O(n) |
| [Quick Sort](./sorting/quick-sort/) | Quick Sort (Three-Way Partitioning) | O(n log n) average, O(n²) worst | O(log n) average, O(n) worst |

The catalog is updated as new solutions are added.

## Platforms

- [CodeHedgehog](https://code.hits.university/)

## Project Goals

- Develop a deeper understanding of algorithms and data structures.
- Improve problem-solving and analytical skills.
- Write efficient and maintainable C++ code.
- Document solutions and track learning progress.

## About

This repository is a personal educational project containing selected algorithmic problems and my own solutions.
