# CSCE 2110 Project 2: Smart Campus Navigation and Facility Analytics
REPO LINK: https://github.com/oib0009/CSCE-2110-Project-2

## Final Submission

### Team Members
- Olu
- Ashish
- Uriel

## Project Goal

This C++ project loads campus data from the instructor-provided files and lets users explore facilities, buildings, and department information through a menu-based program.

## What Is Included

- Data loading and validation
- Custom facility hash table
- Searching facility by ID, name, and category
- Undirected campus graph with BFS reachability, shortest paths, and connectivity reporting
- Department tree with preorder, postorder, and level order traversal
- Department statistics that also includes total departments, number of leaves, and tree height
- Facility category report
- Menu integration and input validation

## Team Responsibilities
- Olu: Data loading and facility hash table
- Ash: Campus graph and BFS
- Uriel: Department tree, menu, and overall integration

## Final Menu

1. View all facilities
2. Search facility by ID
3. Search facilities by complete name
4. Search facilities by category
5. View campus graph
6. Display graph counts and degrees
7. Find reachable buildings (BFS)
8. Find shortest path (BFS)
9. Add department
10. Search department
11. Display department hierarchy
12. Preorder traversal
13. Postorder traversal
14. Level-order traversal
15. Department statistics
16. Facility category report
17. Graph connectivity report
18. Exit
 
The graph uses an undirected adjacency list. BFS supports reachability and shortest paths; shortest paths display the complete route and number of connections. The connectivity report displays building and connection totals, all buildings tied for highest degree, isolated buildings, and connected components.

The facility hash table uses 17 buckets and calculates the hash index using the formula (index * 31 + character) % capacity. Separate chaining is used to handle collisions by storing multiple facilities in the same bucket. Facility IDs are normalized before being stored or searched, and duplicate IDs are rejected.

Facility name and category searches ignore capitalization and surrounding whitespace, display every exact match in file order, and report the match count. The category report groups capitalization variants, preserves the first accepted spelling, and displays counts and percentages.

## Compilation and How To Run
The program is written in C++. The program can be compiled using g++ with C++11.

To compile, open a terminal in the projects root directory! Then run: 
```bash
g++ -std=c++11 -Wall -Wextra -pedantic -I include src/*.cpp -o campus
```
To run the program using the provided data files, use: 
```bash
./campus
```
To run using different data:
```bash
./campus (data file directory goes here)
./campus testdata/hash_collision
./campus testdata/empty_tree
./campus testdata/missing_file
```
The program loads the data files and shows any possible warnings before showing the menu.

## Directory Structure
- data/ - The provided data files for project 2
- include/ - Header files
- src/ - C++ implementation files and main.cpp
- testdata/ - Test files
- .gitignore
- CONTRIBUTIONS.txt - Team member contributions
- README.md - Project information and building/running instruction & plain text version included
- design_document.txt - Data structure design details
- test_results.txt - Milestone 1 and final submission testing results

## Important Requirements

- Keep original provided data files in data/. Store additional testing files in testdata/.
- Keep data loading, hash table, graph, and department tree in separate modules
- Handle missing or invalid data with warnings and summaries
- Validate menu input and avoid crashes
- Keep README.md, CONTRIBUTIONS.txt, design_document.txt, and test_results.txt updated
- Verify the project builds and runs in the UNT CSE CELL environment
