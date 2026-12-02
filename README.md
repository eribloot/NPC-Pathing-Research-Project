# NPC-Pathing-Research-Project

How do we find the most optimal path with our three algorithms? 
 (Brute, Genetic, Breadth-First-Search)
 
 The inputs will use the mazes we have in the 'test' directory, 
 
 the input will consist of a empty maze for each algorithm
the output will be a maze with path found to be the most optimal by each algorithm, mening we should get 9 completed mazes in total with info like steps of the most optimal path, time in milliseconds and algorithm special "memory". 

a solution is considered optimal depending on how fast it gets the result and the least amount of steps. due to the fact that we are trying to catch pacman at a specific point. 

!!!!!TEAM MEMBERS!!!!!!!
Victor Viveros (Genetic and Brute)
Eric Fenton (Main Frame and BFS )
Koby Zhang (research and presentation setup)
Brandon Krantz (?) 

### Algorithms

[Eric Fenton] BFS (Blinky):

No Ai used. (GOAT)

Blinky is using BFS to find the shortest path; to do this, a First-In, First-Out (FIFO) queue is used to manage the active frontier and a visited set to track explored vertices.

The search expands out in even distance layers, strictly in order of discovery, until reaching Pac-Man.


This algorithm guarantees the shortest possible path in O(V+E) time and O(V) space, then reconstructs the route by backtracking parent pointers.



[Victor Viveros] Genetic (Inky):

used CoPilot for implemetation!!!!!!

Inky uses a heuristic Genetic Algorithm to evolve a population of move sequences across generations to reach Pac-Man.

Evaluates each candidate chromosome using a heuristic fitness function while preserving the top-performing route and testing population variants.

Advances each generation via tournament selection, single-point crossover, and random mutation to escape dead-ends without exhaustive traversal.

Runs in O(Gen * Pop * Chromosome Length) time, and O(P * L) space, trading shortest path optimality for bounded heuristic convergence.


[Victor Viveros] Brute (Pinky):

used CoPilot for implementation!!!!!!

Pinky is using DFS via a Last-In, First-Out (LIFO) Stack to plunge down single path branches until hitting a dead end or Pac-Man.

Tracks active path depth and visited states. Upon reaching blocked vertices, pops the stack to backtrack to the most recent unvisited junction.

Finds a valid route without distance layers, which often results in a suboptimal winding path.

Runs in O(V+E) time, and O(V) complexity for recursion/call stack.


### Building and running

in the root folder where you can see src, in the cmd prompt, run the make file and the exe file name is "pathfinder." run it and youll get all 9 tests with data representing each maze set for each algorithm.

### sample input and output

# Input
1. Run mingw32-make
2. run the exe file "pathfinder" 

#Output (only for small,simple.maze)

=== tests/test_inputs/pacman_small_simple.txt (9x9) ===
BFS (Blinky) | Found: YES | Steps (Most optimal path): 12 | Cells inspected: 30 | Most Queue States: 4 | Time: 0.0168 ms

Brute Force (Pinky) | Found: YES | Steps (Most optimal path): 12 | Total Cells inspected : 73 | Most stack Frames: 23 | Time: 0.0145 ms

Genetic (Inky) | Found: YES | Steps (Most optimal path): 66 | Total Genetic Evals.: 2000000 | Candidate Evals. Every Generation: 1000 | Time: 13305.5895 ms

BFS Path:
#########
#S..#...#
#*#.#.#.#
#*#...#.#
#*###.#.#
#*....#.#
#*###.###
#******D#
#########

Brute Force Path:
#########
#S..#...#
#*#.#.#.#
#*#...#.#
#*###.#.#
#*....#.#
#*###.###
#******D#
#########

Genetic Path:
#########
#S**#...#
#*#*#.#.#
#*#***#.#
#*###*#.#
#...**#.#
#.###*###
#.*****D#
#########













