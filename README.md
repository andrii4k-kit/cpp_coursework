# C++ Coursework — KIT Information and Automation Technology(IT-AT)

Selected C++ projects from my coursework at Karlsruhe Institute 
of Technology (2025). Demonstrates fundamentals through 
intermediate concepts: STL, OOP, design patterns, smart pointers, 
and unit testing.

## Projects

### [Sorting Algorithms](./sorting-algorithms/)
STL iterator-based implementations of 7 sorting algorithms 
(selection, insertion, quicksort, mergesort, in-place mergesort, 
heapsort, bogosort). Demonstrates iterator-based generic programming.

### [Game of Life](./game-of-life/)
Conway's Game of Life with Catch2 unit tests. 
Uses pointer-swapping for performance instead of array copying.

### [Chain of Responsibility](./chain-of-responsibility/)
Design pattern implementation with virtual methods, inheritance, 
and `std::unique_ptr` for memory management. Four supporter types 
handle different trouble cases.

### [Console Calculator](./console-calculator/)
Interactive calculator with stringstream-based input parsing 
and operator dispatching.

### [Wordle part 1](./wordle-part1/)
### [Wordle part 2](./wordle-part2/)
Two-part Wordle game implementation (CLI version).

## Concepts Demonstrated
- STL iterators, algorithms, containers
- Object-oriented design (inheritance, polymorphism, const correctness)
- Smart pointers (`unique_ptr`)
- Design patterns (Chain of Responsibility)
- Unit testing with Catch2
- Header/implementation separation

## Note
This is coursework, some functions were predefined by the course, 
others I implemented fully. The code reflects my level after the 
C++ course at KIT.
