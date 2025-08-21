//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point p;
    int speed;
} Car;

typedef struct {
    Car *car;
    int size;
} Queue;

void queue_init(Queue *q) {
    q->car = NULL;
    q->size = 0;
}

void queue_push(Queue *q, Car *car) {
    q->size++;
    q->car = realloc(q->car, q->size * sizeof(Car));
    q->car[q->size - 1] = *car;
}

Car *queue_pop(Queue *q) {
    if (q->size == 0)
        return NULL;
    q->size--;
    return &q->car[q->size];
}

bool queue_is_empty(Queue *q) {
    return q->size == 0;
}

int main() {
    int n, m, t;
    scanf("%d %d %d", &n, &m, &t);
    
    Car *cars = malloc(n * sizeof(Car));
    for (int i = 0; i < n; i++)
        scanf("%d %d %d", &cars[i].p.x, &cars[i].p.y, &cars[i].speed);
    
    Queue *queues[m];
    for (int i = 0; i < m; i++)
        queue_init(&queues[i]);
    
    for (int i = 0; i < t; i++) {
        for (int j = 0; j < n; j++) {
            Car *car = &cars[j];
            int q = (car->p.x + car->p.y) % m;
            if (queue_is_empty(&queues[q]))
                queue_push(&queues[q], car);
            else {
                Car *qcar = queue_pop(&queues[q]);
                if (qcar->p.x == car->p.x && qcar->p.y == car->p.y)
                    queue_push(&queues[q], car);
                else {
                    queue_push(&queues[q], qcar);
                    queue_push(&queues[q], car);
                }
            }
            car->p.x += car->speed;
        }
        for (int j = 0; j < m; j++) {
            while (!queue_is_empty(&queues[j]))
                printf("%d %d\n", queue_pop(&queues[j])->p.x, queue_pop(&queues[j])->p.y);
        }
    }
    return 0;
}