# Graph Analyzer
---
Command-line **C++** program for analyzing multiple undirected graphs given in adjacency-list form.  

### Input format
- First line: `k` — number of graphs
- For each graph:
    - `n` — number of vertices (1..n)
    - then `n` lines describing adjacency:
        - `s v1 v2 ... vs` where `s` is the number of neighbors of this vertex

Vertices in input are indexed from **1**, internally the program uses **0-based** indices.

### Output (per graph, in this exact order)
1. **Degree sequence** — `n` numbers
2. **Number of connected components** — integer
3. **Is bipartite** — `T` / `F`
4. **Vertex eccentricities** (within connected components) — `n` numbers
5. **Vertex colors** using:
    - 5a) **Greedy** coloring in natural vertex order (1..n) — `n` numbers
    - 5b) **LF (Largest First)** coloring (ties by vertex id) — `n` numbers
6. **Number of edges in the complement graph** — integer

### Implemented algorithms
- **BFS**:
    - connected components counting
    - bipartite test (2-coloring check)
    - distances used for eccentricity computation
- **Merge sort** on `(degree, vertex_id)` pairs for degree sequence + LF order
- **Graph coloring**:
    - greedy in vertex-id order
    - LF order coloring (Largest First)
- **Complement edges**:
    - computed from `n(n−1)/2 − m`, where `m` is the number of edges

### Notes about implementation
- Custom queue implemented with a circular array
- Graph stored as adjacency arrays per vertex (`new[]/delete[]`), no external dependencies
- Output colors are printed as natural numbers starting from **1**