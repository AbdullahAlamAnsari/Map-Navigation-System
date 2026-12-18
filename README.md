# Smart Campus Navigation System

A C++ Data Structures & Algorithms project that represents a campus as an
undirected weighted graph. Places are vertices, and roads are weighted edges.

## Features

- Add, deactivate, and identify places.
- Add and remove two-way roads.
- Store roads in adjacency lists using linked lists.
- BFS for the route with the fewest roads/stops.
- Iterative DFS for traversal and reachability.
- Dijkstra's algorithm for shortest distances.
- Reconstruct routes using a parent array and Stack.
- Sort facilities by distance using Bubble Sort.
- Find the last facility within a distance limit using binary search.
- Load the campus dataset from `places.txt` and `roads.txt`.
- View the map and algorithm results in `index.html`.

## Algorithms and data structures

| Concept | Where it is used |
|---|---|
| Graph (adjacency list) | Stores places and roads |
| Dynamic arrays | Stores places, road lists, distances, parents, and visited flags |
| Singly linked lists | Stores each place's neighbouring roads |
| Queue | BFS |
| Stack | Iterative DFS and route reconstruction |
| Linear scan | Selects the next closest unvisited place in Dijkstra |
| Parent array | Reconstructs the selected route |
| Bubble Sort | Sorts facilities by distance |
| Binary Search | Finds the last facility within a distance limit |

**Dijkstra does not use a priority queue in this version.** It scans the
`best[]` array to find the unvisited place with the smallest known distance.
All road distances must be non-negative.

## Project structure

```text
Dsa/
│
├── include/
│   ├── Place.h
│   ├── LinkedList.h
│   ├── Graph.h
│   ├── algorithm.h
│   ├── basics/
│   │   ├── stack.h
│   │   └── queue.h
│   └── Data loader/
│       ├── DataLoader.h
│       └── demo_load.cpp
│
├── test/
│   └── test_stage.cpp
├── demo_load.cpp
├── places.txt
├── roads.txt
├── index.html
└── README.md
```

## Requirements

- Windows with Command Prompt (CMD)
- A C++ compiler such as G++ (MinGW-w64)
- C++11 or later

## Run the main demo in Windows CMD

Open CMD and run these commands:

```bat
cd /d D:\Dsa
g++ -std=c++11 -Iinclude demo_load.cpp -o demo.exe
demo.exe
```

The first command moves CMD into the project folder. The second command
compiles the C++ source and creates `demo.exe`. The third command runs it.

**Whenever you change a `.cpp` or `.h` file, compile again before running:**

```bat
g++ -std=c++11 -Iinclude demo_load.cpp -o demo.exe
demo.exe
```

If you only change `places.txt` or `roads.txt`, you do not need to compile
again. Run `demo.exe` again because the dataset is loaded when the program
starts.

## Run the separate DataLoader demo

From the same `Dsa` folder:

```bat
cd /d D:\Dsa
g++ -std=c++11 -Iinclude "include\Data loader\demo_load.cpp" -o loader_demo.exe
loader_demo.exe
```

## Run the small test program

From the `Dsa` folder:

```bat
cd /d D:\Dsa
g++ -std=c++11 -Iinclude test\test_stage.cpp -o test_stage.exe
test_stage.exe
```

## Open the browser visualizer

From CMD:

```bat
cd /d D:\Dsa
start index.html
```

The visualizer opens in your default browser. It is separate from the
C++ console demo.

### Refresh the visualizer with updated data files

1. Open `index.html`.
2. Select the **Graph & Data** tab.
3. Use the file picker to select the updated `places.txt` and `roads.txt`
   files together.
4. The visualizer reloads the graph using those files.

The visualizer's Dijkstra implementation also uses a simple array scan,
not a priority queue. Its reachability checks use iterative DFS, and its
facility sorting uses Bubble Sort to match the current C++ headers.

## Example: BFS versus Dijkstra

Suppose the roads are:

```text
Home ----200m---- Market ----300m---- Bank
  \                                /
   ---------------900m-------------
```

- BFS can choose the direct route because it uses one road.
- Dijkstra chooses Home → Market → Bank because the total distance is
  500m instead of 900m.

BFS minimizes the number of roads. Dijkstra minimizes total distance.

## Notes

- `places.txt` uses this format:

  ```text
  id|name|type|active|x|y
  ```

- `roads.txt` uses this format:

  ```text
  placeA placeB distance
  ```

- Roads are two-way and distances are in metres.
- Inactive place IDs are kept but cannot be used for routes.
- Dijkstra requires non-negative road distances.

## Authors

Abdullah Alam Ansari  
Eihaab Ahmed Rashid

Built with C++ and Data Structures & Algorithms.
