#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include "queue.h"

// Creates a graph with the specified number of vertices
graph_l *create_graph(int num_vertices) {
    if(num_vertices <= 0) return NULL;
    graph_l *g = malloc(sizeof(graph_l));
    if(g == NULL) return NULL;
    g->num_vertices = num_vertices;
    // Allocate and initialize the adjacency list
    g->adj_list = malloc(num_vertices * sizeof(elem *));
    if(g->adj_list == NULL){
        free(g);
        return NULL;
    }
    for(int i = 0; i < num_vertices; i++) {
        g->adj_list[i] = NULL;
    }
    return g;
}

// Adds an undirected edge between two vertices
void add_edge(graph_l *g, int src, int dest) {
    if(g == NULL || src < 0 || src >= g->num_vertices ||
       dest < 0 || dest >= g->num_vertices) {
        return;
    }
    elem *current = g->adj_list[src];
    while(current != NULL) {
        if(current->info == dest){
            // Edge already exists; no duplicates allowed} return;
            return;
        }
        current = current->next;
    }
    // Create a node for each direction of the edge
    elem *new_node = malloc(sizeof(elem));
    if(new_node == NULL) return;
    elem *new_node2 = malloc(sizeof(elem));
    if(new_node2 == NULL){
        free(new_node);
        return;
    }
    new_node->info = dest;
    new_node->next = g->adj_list[src];
    new_node2->info = src;
    new_node2->next = g->adj_list[dest];
    g->adj_list[src] = new_node;
    g->adj_list[dest] = new_node2;
}

// Prints the adjacency list of each vertex
void print_graph(graph_l *g) {
    if(g == NULL) return;
    for(int i = 0; i < g->num_vertices; i++) {
        printf("Vertex %d: ", i);
        elem *current = g->adj_list[i];
        while(current != NULL){
            printf("%d -> ", current->info);
            current = current->next;
        }
        printf("NULL\n");
    }
}

// Frees all memory allocated for the graph
void free_graph(graph_l *g) {
    if(g == NULL) return;
    for(int i = 0; i < g->num_vertices; i++){
        elem *current = g->adj_list[i];
        while(current != NULL){
            elem *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(g->adj_list);
    free(g);
}

// Performs Breadth-First Search starting from a given vertex
void bfs(graph_l *g, int start_vertex) {
    if(g == NULL || start_vertex < 0 ||
       start_vertex >= g->num_vertices) return;
    int *visited = malloc(g->num_vertices * sizeof(int));
    if(visited == NULL) return;
    for(int i = 0; i < g->num_vertices; i++){
        visited[i] = 0;
    }
    visited[start_vertex] = 1;
    queue *q = create_queue();
    if(q == NULL){
        free(visited);
        return;
    }
    enqueue(q, start_vertex);
    while(!is_empty(q)){
        int current_vertex = dequeue(q);
        printf("%d ", current_vertex);
        elem *current = g->adj_list[current_vertex];
        while(current != NULL){
            if(!visited[current->info]){
                visited[current->info] = 1;
                enqueue(q, current->info);
            }
            current = current->next;
        }
    }
    free(visited);
    free_queue(q);
}

// Calculates the shortest distance from the starting vertex
// to every other vertex using BFS
void bfs_distances(graph_l *g, int start_vertex) {
    if(g == NULL || start_vertex < 0 ||
       start_vertex >= g->num_vertices) return;
    int *distances = malloc(g->num_vertices * sizeof(int));
    if(distances == NULL) return;
    // -1 indicates an unvisited or unreachable vertex
    for(int i = 0; i < g->num_vertices; i++){
        distances[i] = -1;
    }
    distances[start_vertex] = 0;
    queue *q = create_queue();
    if(q == NULL){
        free(distances);
        return;
    }
    enqueue(q, start_vertex);
    while(!is_empty(q)){
        int current_vertex = dequeue(q);
        elem *current = g->adj_list[current_vertex];
        while(current != NULL){
            if(distances[current->info] == -1){
                // The neighbor is one edge farther from the source
                distances[current->info] = distances[current_vertex] + 1;
                enqueue(q, current->info);
            }
            current = current->next;
        }
    }
    printf("Distances from vertex %d:\n", start_vertex);
    for(int i = 0; i < g->num_vertices; i++){
        printf("Vertex %d: %d\n", i, distances[i]);
    }
    free(distances);
    free_queue(q);
}
