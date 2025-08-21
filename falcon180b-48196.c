//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define BAG_DELAY (rand() % 5)
#define CONVEYOR_DELAY (rand() % 10)

typedef struct {
    int id;
    int destination_conveyor;
    int current_conveyor;
    int arrived;
} Bag;

Bag bags[NUM_BAGS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *bag_thread(void *param) {
    int id = *(int *) param;
    Bag *bag = &bags[id];

    sleep(BAG_DELAY);

    pthread_mutex_lock(&mutex);
    bag->arrived = 1;
    pthread_mutex_unlock(&mutex);

    int start_conveyor = rand() % NUM_CONVEYORS;
    bag->current_conveyor = start_conveyor;

    while (bag->current_conveyor!= bag->destination_conveyor) {
        sleep(CONVEYOR_DELAY);
        pthread_mutex_lock(&mutex);
        int next_conveyor = (bag->current_conveyor + 1) % NUM_CONVEYORS;
        if (next_conveyor!= bag->destination_conveyor) {
            bag->current_conveyor = next_conveyor;
        }
        pthread_mutex_unlock(&mutex);
    }

    printf("Bag %d has reached its destination on conveyor %d\n", id, bag->current_conveyor);

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination_conveyor = rand() % NUM_CONVEYORS;
    }

    pthread_t threads[NUM_BAGS];

    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_create(&threads[i], NULL, bag_thread, &i);
    }

    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}