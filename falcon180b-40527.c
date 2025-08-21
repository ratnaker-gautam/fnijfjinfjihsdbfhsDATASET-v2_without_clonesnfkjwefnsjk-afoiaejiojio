//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_THREADS 10
#define NUM_CONVEYOR_SEGMENTS 5
#define NUM_WAITING_AREAS 3
#define BAG_SIZE 10

typedef struct {
    int bag_id;
    int destination;
    int conveyor_segment;
    int waiting_area;
    int stage;
    time_t time_stamp;
} Bag;

Bag bags[NUM_BAGS];

void *bag_handler(void *arg) {
    int thread_id = *((int *) arg);

    for (int i = thread_id * NUM_BAGS / NUM_THREADS; i < (thread_id + 1) * NUM_BAGS / NUM_THREADS; i++) {
        Bag *bag = &bags[i];

        while (bag->stage!= 3) {
            switch (bag->stage) {
                case 0:
                    // Bag has just arrived
                    bag->time_stamp = time(NULL);
                    bag->conveyor_segment = rand() % NUM_CONVEYOR_SEGMENTS;
                    bag->waiting_area = rand() % NUM_WAITING_AREAS;
                    bag->stage = 1;
                    break;
                case 1:
                    // Bag is on the conveyor belt
                    printf("Bag %d is on conveyor segment %d\n", bag->bag_id, bag->conveyor_segment);
                    sleep(1);
                    bag->stage = 2;
                    break;
                case 2:
                    // Bag has reached the waiting area
                    printf("Bag %d has reached waiting area %d\n", bag->bag_id, bag->waiting_area);
                    sleep(2);
                    bag->stage = 3;
                    break;
            }
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, bag_handler, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}