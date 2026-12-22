#include <stdio.h>
#include "graph.h"

int main() {
    graph_l *g = create_graph(4);

    printf("Graph before test:\n");
    print_graph(g);
    add_edge(g, 0, 1);
    add_edge(g, 1, 1);
    add_edge(g, 2, 1);
    add_edge(g, 1, 2);
    add_edge(g, 1, 3);
    add_edge(g, 2, 3);
    printf("\nGraph after test:\n");
    print_graph(g);

    printf("BFS starting from vertex 0:\n");
    bfs(g, 0);
    printf("\n\n");
    bfs_distances(g, 0);

    printf("\n");

    free_graph(g);
    
    graph_l *test = create_graph(2);

    add_edge(test, 0, 1);

    print_graph(test);

    free_graph(test);

    return 0;
}