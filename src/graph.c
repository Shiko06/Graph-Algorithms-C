#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include "queue.h"

graph_l *create_graph(int num_vertices) {
    graph_l *g = malloc(sizeof(graph_l));
    if(g == NULL) return NULL;
    g->num_vertices = num_vertices;
    if (num_vertices <= 0) return NULL;
    g->adj_list = malloc(num_vertices * sizeof(elem *));
    if(g->adj_list == NULL){
        free(g);
        return NULL;
    }
    for (int i = 0; i < num_vertices; i++) {
        g->adj_list[i] = NULL;
    }
    return g;
}

void  add_edge(graph_l *g, int src, int dest) {
    if (src < 0 || src >= g->num_vertices || dest < 0 || dest >= g->num_vertices) {
        return;
    }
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

void print_graph(graph_l *g) {
    if(g == NULL) return;
    for(int i=0; i<g->num_vertices; i++) {
        printf("Vertex %d: ", i);
        elem *current = g->adj_list[i];
        while(current != NULL){
            printf("%d -> ", current->info);
            current = current->next;
        }
        printf("NULL\n");
    }
}

void free_graph(graph_l* g) {
    if(g == NULL) return;
    for(int i=0; i<g->num_vertices; i++){
        elem * current = g->adj_list[i];
        while(current != NULL){
            elem* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(g->adj_list);
    free(g);
}

void bfs(graph_l* g, int start_vertex){
    if(g == NULL || start_vertex < 0 || start_vertex >= g->num_vertices) return;
    int *visited = malloc(g->num_vertices * sizeof(int));
    if(visited == NULL) return;
    for(int i=0; i<g->num_vertices; i++){
        visited[i]=0;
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

void bfs_distances(graph_l* g, int start_vertex){
    if(g == NULL || start_vertex < 0 || start_vertex >= g->num_vertices) return;
    int *distances = malloc(g->num_vertices * sizeof(int));
    if(distances == NULL) return;
    for(int i=0; i<g->num_vertices; i++) distances[i]=-1;
    distances[start_vertex] = 0;
    queue *q = create_queue();
    if(q == NULL){
        free(distances);
        return;
    }
    enqueue(q, start_vertex);
    while(!is_empty(q)){
        int current_vertex = dequeue(q);
        elem* current = g->adj_list[current_vertex];
        while(current != NULL){
            if(distances[current->info] == -1){
                distances[current->info] = distances[current_vertex] + 1;
                enqueue(q, current->info);
            }
            current = current->next;
        }
    }
    printf("Distances from vertex %d:\n", start_vertex);
    for(int i=0; i<g->num_vertices; i++){
        printf("Vertex %d: %d\n", i, distances[i]);
    }
    free(distances);
    free_queue(q);
}