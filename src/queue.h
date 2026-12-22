#ifndef QUEUE_H
#define QUEUE_H

typedef struct queue_node{
    int info;
    struct queue_node * next;
} queue_node;

typedef struct queue{
    queue_node *front;
    queue_node *rear;
} queue;

queue *create_queue();
void enqueue(queue *q, int value);
int dequeue(queue *q);
int is_empty(queue *q);
void free_queue(queue *q);

#endif