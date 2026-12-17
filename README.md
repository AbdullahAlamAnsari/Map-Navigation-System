::: {align="center"}
# 🗺️ Smart Campus Navigation System

### A C++ Data Structures & Algorithms Project

Navigate a connected network of places, discover routes, and find nearby
facilities using classic graph algorithms.

`<br>`{=html}

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=cplusplus)
![Focus](https://img.shields.io/badge/Focus-Data%20Structures%20%26%20Algorithms-7c3aed?style=for-the-badge)
![Status](https://img.shields.io/badge/Project-Academic%20Project-16a34a?style=for-the-badge)
:::

------------------------------------------------------------------------

## ✨ Overview

**Smart Campus Navigation System** is a C++ project that models a campus
or local area as a graph. Each location is represented as a vertex,
while roads connecting locations are represented as weighted edges.

The project uses custom data structures and graph algorithms to perform
navigation tasks such as finding routes, calculating shortest distances,
checking connectivity, and organizing nearby facilities.

The main goal is to apply Data Structures & Algorithms concepts to a
practical, real-world navigation problem.

## 🚀 Features

-   **Place Management** --- add, deactivate, and identify locations.
-   **Road Management** --- create and remove roads with distance
    values.
-   **Graph Visualization** --- display locations and their connected
    roads.
-   **Fewest-Stops Route** --- use Breadth-First Search (BFS) to find a
    route with the minimum number of roads.
-   **Shortest-Distance Route** --- use Dijkstra's algorithm to find a
    route with the minimum total distance.
-   **Depth-First Search** --- explore connected locations using
    recursive and iterative DFS.
-   **Connectivity Checking** --- determine whether one location can
    reach another.
-   **Unreachable Places** --- list active locations that cannot be
    reached from a selected starting point.
-   **Facility Sorting** --- arrange facilities by distance.
-   **Distance Filtering** --- use binary search to find the last
    facility within a given distance limit.

## 🧠 Data Structures & Algorithms

  -----------------------------------------------------------------------
  Concept                             Where it is used
  ----------------------------------- -----------------------------------
  Graph (Adjacency List)              Represents locations and roads

  Dynamic Arrays                      Stores places and adjacency lists

  Singly Linked Lists                 Stores roads connected to each
                                      place

  Queue                               Supports BFS traversal

  Stack                               Supports DFS and route
                                      reconstruction

  Priority Queue / Min-Heap           Selects the closest unprocessed
                                      location in Dijkstra

  Parent Array                        Reconstructs the selected route

  Merge Sort                          Sorts larger facility lists

  Insertion Sort                      Sorts smaller facility lists

  Bubble Sort                         Additional sorting implementation

  Binary Search                       Filters facilities by maximum
                                      distance
  -----------------------------------------------------------------------

## 🧭 How the Navigation Works

The map is represented as an **undirected weighted graph**:

-   Each place has a unique ID.
-   Each road connects two places.
-   Each road stores a distance.
-   Since roads are undirected, a connection between `A` and `B` is
    stored in both adjacency lists.

### Choosing the right algorithm

  Algorithm   Purpose                            What it minimizes
  ----------- ---------------------------------- -------------------------
  BFS         Find a route with fewer stops      Number of roads (edges)
  Dijkstra    Find the shortest-distance route   Total distance

> **Note:** BFS does not minimize metres when road lengths differ.
> Dijkstra is used for minimum total distance and requires non-negative
> edge weights.

## 🗂️ Project Structure

The project is organized into separate header files so that data
representation and algorithms remain easier to understand and maintain.

``` text
Dsa/
│
├── include/
│   ├── Place.h          # Place, Edge, and User structures
│   ├── LinkedList.h     # Linked list used for adjacency lists
│   ├── Graph.h          # Graph representation and road management
│   ├── stack.h          # Custom stack
│   ├── queue.h          # Custom queue and min-heap priority queue
│   ├── algorithm.h      # Traversal, routing, sorting, and searching
│   └── DataLoader.h     # Loads places.txt and roads.txt
├── test/test_stage.cpp  # Small test program
├── demo_load.cpp        # Program entry point
├── places.txt           # 200 places
├── roads.txt            # Roads between places
├── index.html           # Web visualizer
└── README.md
```

*Update this tree if your repository uses different filenames or
folders.*

## ⚙️ Getting Started

### Requirements

-   A C++ compiler (G++, Clang, or MSVC)
-   A code editor or IDE
-   C++11 or later

### Compile

Compile from the `Dsa` folder:

``` bash
g++ -std=c++11 -Iinclude demo_load.cpp -o navigation
```

### Run

**Windows PowerShell:**

``` powershell
.\navigation.exe
```

**Linux / macOS:**

``` bash
./navigation
```

## 📌 Example Graph

A simple example of the graph structure:

``` text
       200m          300m
 Home ------ Market ------ Bank
   \                       /
    \-------- 900m --------/
```

Possible routes from **Home** to **Bank**:

-   Direct route: 900m
-   Through Market: 200m + 300m = 500m

**BFS** may choose the direct route because it uses one road.\
**Dijkstra** chooses the route through Market because its total distance
is only 500m.

## 🎯 Learning Outcomes

Through this project, the following concepts are practiced:

-   Representing real-world networks using graphs.
-   Implementing adjacency lists with linked lists.
-   Understanding BFS and DFS traversal.
-   Comparing minimum-edge routes with minimum-weight routes.
-   Applying Dijkstra's shortest-path algorithm.
-   Reconstructing paths using parent arrays and stacks.
-   Implementing sorting and binary-search techniques.
-   Managing dynamically allocated memory in C++.

## 🔮 Future Improvements

-   Add a graphical map interface.
-   Support route preferences such as accessible or closed roads.
-   Add facility categories and nearest-facility recommendations.
-   Improve input validation and error handling.
-   Add automated test cases for graph operations and algorithms.

## 👨‍💻 Author

**Abdullah Alam Ansari**\
BS Computer Science Student

------------------------------------------------------------------------

::: {align="center"}
### Built with C++ • Powered by Data Structures & Algorithms

⭐ If you find this project interesting, consider giving the repository
a star!
:::
