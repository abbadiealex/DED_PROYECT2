#include "Queue.h"

// Crear cola vacia
queue queue_create() {
    queue q = (queue) malloc(sizeof(struct str_queue));
    q->front = q->rear = NULL;
    q->count = 0;
    return q;
}

// Insertar usuario al final
void queue_enqueue(queue q, user u) {
    node nuevo = (node) malloc(sizeof(struct str_node));
    nuevo->data = u;
    nuevo->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = nuevo;
    } else {
        q->rear->next = nuevo;
        q->rear = nuevo;
    }
    q->count++;
    printf("Usuario %s agregado a la cola.\n", u->username);
}

// Sacar usuario
user queue_dequeue(queue q) {
    if (q->front == NULL) {
        printf("Cola vacia.\n");
        return NULL;
    }

    node temp = q->front;
    user u = temp->data;
    q->front = q->front->next;

    if (q->front == NULL)
        q->rear = NULL;

    free(temp);
    q->count--;
    return u;
}

int queue_isEmpty(queue q) {
    return (q->count == 0);
}

// Imprimir cola
void queue_print(queue q) {
    printf("\n===== COLA DE REVISION =====\n");
    if (q->count == 0) {
        printf("Cola vacia.\n");
        return;
    }

    node temp = q->front;
    int i = 1;
    while (temp != NULL) {
        printf("%d) %s\n", i++, temp->data->username);
        temp = temp->next;
    }
}
