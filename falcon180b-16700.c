//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_BAGS 1000
#define NUM_CONVEYORS 10

typedef struct {
    int id;
    int destination;
    int current_conveyor;
    int next_conveyor;
} Bag;

Bag bags[NUM_BAGS];

void *conveyor(void *arg) {
    int id = *(int *) arg;

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].current_conveyor == id && bags[i].next_conveyor == -1) {
            bags[i].current_conveyor = -1;
            bags[i].next_conveyor = get_next_conveyor(id);
        }
    }
}

int get_next_conveyor(int current_conveyor) {
    int next_conveyor = -1;

    if (current_conveyor == 0) {
        next_conveyor = 1;
    } else if (current_conveyor == NUM_CONVEYORS - 1) {
        next_conveyor = 0;
    } else {
        next_conveyor = current_conveyor + 1;
    }

    return next_conveyor;
}

int main() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % NUM_CONVEYORS;
    }

    pthread_t threads[NUM_CONVEYORS];

    for (i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&threads[i], NULL, conveyor, (void *) i);
    }

    for (i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}