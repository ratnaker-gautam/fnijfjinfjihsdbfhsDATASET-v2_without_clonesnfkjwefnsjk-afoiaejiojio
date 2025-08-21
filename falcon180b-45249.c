//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_BAGS 10
#define NUM_WORKERS 5
#define NUM_PLANES 3

typedef struct {
    int id;
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
pthread_mutex_t bag_mutex;

void init_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_PLANES + 1;
        bags[i].status = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Status %d\n", bags[i].id, bags[i].destination, bags[i].status);
    }
}

void *worker(void *arg) {
    int id = *(int *) arg;
    while (1) {
        pthread_mutex_lock(&bag_mutex);
        int bag_id = -1;
        int i;
        for (i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 0) {
                bag_id = i;
                break;
            }
        }
        if (bag_id == -1) {
            pthread_mutex_unlock(&bag_mutex);
            break;
        }
        bags[bag_id].status = id;
        printf("Worker %d picked up Bag %d\n", id, bag_id);
        pthread_mutex_unlock(&bag_mutex);
        sleep(1);
        pthread_mutex_lock(&bag_mutex);
        bags[bag_id].status = 0;
        printf("Worker %d delivered Bag %d\n", id, bag_id);
        pthread_mutex_unlock(&bag_mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    int i;
    pthread_t workers[NUM_WORKERS];
    init_bags();
    for (i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&workers[i], NULL, worker, (void *) i);
    }
    for (i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }
    return 0;
}