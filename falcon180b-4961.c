//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_WORKERS 10

typedef struct {
    int id;
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int conveyor_belts[NUM_CONVEYORS];
int worker_threads[NUM_WORKERS];

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CONVEYORS;
        bags[i].status = 0;
    }
}

void init_conveyor_belts() {
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_belts[i] = 0;
    }
}

void init_worker_threads() {
    for (int i = 0; i < NUM_WORKERS; i++) {
        worker_threads[i] = 0;
    }
}

void *worker(void *arg) {
    int worker_id = *(int *) arg;
    while (1) {
        int conveyor_id = rand() % NUM_CONVEYORS;
        pthread_mutex_lock(&conveyor_belts[conveyor_id]);
        Bag bag = bags[conveyor_belts[conveyor_id]];
        conveyor_belts[conveyor_id] = (conveyor_belts[conveyor_id] + 1) % NUM_BAGS;
        pthread_mutex_unlock(&conveyor_belts[conveyor_id]);
        if (bag.destination == worker_id) {
            printf("Worker %d picked up bag %d from conveyor belt %d.\n", worker_id, bag.id, conveyor_id);
            bag.status = 1;
        } else {
            printf("Worker %d moved bag %d to conveyor belt %d.\n", worker_id, bag.id, conveyor_id);
        }
        usleep(100000);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    init_bags();
    init_conveyor_belts();
    init_worker_threads();

    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&worker_threads[i], NULL, worker, &i);
    }

    while (1) {
        usleep(100000);
    }

    return 0;
}