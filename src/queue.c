#include <stdlib.h>
#include "queue.h"

// Creates an empty queue
queue *create_queue() {
    queue *q = malloc(sizeof(queue));
    if(q == NULL) return NULL;
    q->front = NULL;
    q->rear = NULL;
    return q;
}

// Inserts a new element at the rear of the queue
void enqueue(queue *q, int value){
    if(q == NULL) return;
    queue_node *new_node = malloc(sizeof(queue_node));
    if(new_node == NULL) return;

    new_node->info = value;
    new_node->next = NULL;
    // If the queue is empty, the new node is both front and rear
    if(q->rear == NULL) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

// Removes and returns the front element
// Returns -1 if the queue is empty or invalid
int dequeue(queue *q){
    if(q == NULL || q->front == NULL) return -1;
    queue_node *temp = q->front;
    int value = temp->info;
    q->front = q->front->next;
    // If the queue becomes empty, reset the rear pointer
    if(q->front == NULL){
        q->rear = NULL;
    }
    free(temp);
    return value;
}

// Checks whether the queue is empty
int is_empty(queue *q){
    return q == NULL || q->front == NULL;
}

// Frees all nodes and the queue itself
void free_queue(queue *q){
    if(q == NULL) return;
    queue_node *current = q->front;
    while(current != NULL){
        queue_node *temp = current;
        current = current->next;
        free(temp);
    }
    free(q);
}
