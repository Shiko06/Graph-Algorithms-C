#ifndef GRAPH_H
#define GRAPH_H

// Node of an adjacency list
typedef struct elem {
    int info;
    struct elem *next;
} elem;

// Graph represented using adjacency lists
typedef struct graph_list {
    int num_vertices;
    elem **adj_list;
} graph_l;

// Graph management functions
graph_l *create_graph(int num_vertices);
void add_edge(graph_l *g, int src, int dest);
void print_graph(graph_l *g);
void free_graph(graph_l *g);

// Graph traversal algorithms
void bfs(graph_l *g, int start_vertex);
void bfs_distances(graph_l *g, int start_vertex);

#endif