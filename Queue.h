#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include "Net.h"

typedef struct str_node* node;
typedef struct str_queue* queue;

struct str_node {
    user data;
    node next;
};

struct str_queue {
    node front;
    node rear;
    int count;
};

queue queue_create();
void queue_enqueue(queue q, user u);
user queue_dequeue(queue q);
int queue_isEmpty(queue q);
void queue_print(queue q);

#endif
