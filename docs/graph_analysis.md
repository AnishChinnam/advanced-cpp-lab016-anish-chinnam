# Advanced Graph Algorithms Lab

## Core concepts
This assignment focuses on directed graphs, traversal methods, and strongly connected components.

### Required methods
Students should implement:
- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- inDegree
- outDegree
- bfs
- dfs
- hasPath
- shortestPath
- stronglyConnectedComponents
- isStronglyConnected

## Analysis questions
Explain:
- the difference between BFS and DFS;
- why SCC detection is useful in dependency graphs and social networks;
- how adjacency maps improve lookup and update operations;
- the complexity of traversal and SCC computation;
- how shortest-path algorithms differ from simple reachability checks.

## Writing prompt
Describe when a directed graph is more suitable than an undirected graph, and explain how SCCs reveal the structure of strongly connected regions in a network.

## Analysis

A directed graph is useful for a network of one-way streets. An edge from A to B says that travel from A to B is allowed, while a separate edge describes the reverse direction. Each adjacency map stores a neighbor and its edge weight together. Looking up, inserting, or deleting a specific edge takes O(1) expected time. Out-degree is the number of entries in the vertex's map, and in-degree requires checking the other maps in O(V) expected time.

BFS processes a queue and visits vertices by increasing hop count. DFS uses a stack and explores a branch before returning to other choices. Both take O(V + E) time and list reachability through outgoing edges. Weighted shortest paths depend on total cost, so this implementation relaxes edges using Bellman–Ford. It runs in O(VE + E log E + V) time including the sorted edge list, and detects when a negative cycle makes the requested distance undefined.

A strongly connected component groups vertices that can all reach one another. In a dependency graph, a component with several vertices can reveal a group of mutually dependent modules. In a directed social network, components distinguish groups with two-way chains of connections from groups linked only in one direction. Kosaraju's algorithm first records DFS finishing order, then traverses the reversed graph in decreasing finish order. Each second-pass traversal discovers one component. Building the reversed graph and doing both passes takes O(V + E) time and space.
