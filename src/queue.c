#include <stdlib.h>
#include "queue.h"

queue *create_queue() {
    queue *q = malloc(sizeof(queue));
    if(q == NULL) return NULL;
    q->front = NULL;
    q->rear = NULL;
    return q;
}

void enqueue(queue* q, int value){
    if(q == NULL) return;
    queue_node *new_node = malloc(sizeof(queue_node));
    if(new_node == NULL) return;
    new_node->info = value;
    new_node->next = NULL;
    if(q->rear == NULL) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

int dequeue(queue* q){
    if(q == NULL || q->front == NULL) return -1;
    queue_node *temp = q->front;
    int value = temp->info;
    q->front = q->front->next;
    if(q->front == NULL){
        q->rear = NULL;
    }
    free(temp);
    return value;
}

int is_empty(queue* q){
    return q->front == NULL || q->front == NULL;
}

void free_queue(queue* q){
    if(q == NULL) return;
    queue_node *current = q->front;
    while(current != NULL){
        queue_node *temp = current;
        current = current->next;
        free(temp);
    }
    free(q);
}