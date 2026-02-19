````markdown
# DSA Summative Project

**Student:** [Your Full Name]
**Course:** Data Structures and Algorithms
**Institution:** African Leadership University
**Submission Date:** 19 February 2026
**GitHub Repository:** https://github.com/Maxtoshie/dsa-summative_project

---

## Project Overview

This project implements five core data structures and algorithms in C (GNU89 standard), each applied to a practical real-world scenario.

| Question | Structure / Algorithm | Application Scenario |
|----------|----------------------|----------------------|
| Q1 | Doubly Linked List (fixed buffer) | Smart Energy Meter Logging |
| Q2 | Binary Search Tree + Levenshtein | Industrial Command Authorization |
| Q3 | Directed Graph + Adjacency Matrix | Social Interaction Mapping |
| Q4 | Dijkstra’s Algorithm | Cloud Network Routing |
| Q5 | Huffman Coding | Industrial Log Compression |

All programs compile using strict GCC flags:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89
````

---

## Build Instructions

```bash
make re      # clean and rebuild all executables
make clean   # remove compiled files
make check   # optional: Betty style checker
```

Executables:

* `./event_log`
* `./auth_tree`
* `./social_graph`
* `./route_opt`
* `./huffman`

---

## Running Programs

### Q1 – Event Log

```bash
./event_log
```

Commands: `n`, `p`, `r`, `h`, `c`, `x`

### Q2 – Authorization Tree

```bash
./auth_tree
```

Requires `approved_commands.txt`

### Q3 – Social Graph

```bash
./social_graph
```

### Q4 – Route Optimization

```bash
./route_opt
```

### Q5 – Huffman Compression

```bash
./huffman compress machine_log.txt
./huffman decompress
```

---

## Files Included

* event_log.c
* auth_tree.c
* social_graph.c
* route_opt.c
* huffman.c
* Makefile
* demo.sh
* approved_commands.txt (sample)
* machine_log.txt (sample)
