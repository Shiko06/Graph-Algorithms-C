#include <stdio.h>
#include "graph.h"

int main() {
    graph_l *g = create_graph(4);

    add_edge(g, 0, 1);
    add_edge(g, 0, 2);
    add_edge(g, 1, 3);
    add_edge(g, 2, 3);

    printf("BFS starting from vertex 0:\n");
    bfs(g, 0);
    printf("\n\n");
    bfs_distances(g, 0);

    printf("\n");

    free_graph(g);

    return 0;
}