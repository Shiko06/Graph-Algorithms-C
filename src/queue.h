#ifndef QUEUE_H
#define QUEUE_H

// Node of the queue
typedef struct queue_node {
    int info;
    struct queue_node *next;
} queue_node;

// FIFO queue implemented using a linked list
typedef struct queue {
    queue_node *front;
    queue_node *rear;
} queue;

// Queue management functions
queue *create_queue();
void enqueue(queue *q, int value);
int dequeue(queue *q);
int is_empty(queue *q);
void free_queue(queue *q);

#endif
