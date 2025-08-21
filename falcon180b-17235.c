//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_THREADS 5
#define BAG_SIZE 10
#define BAG_WEIGHT_LIMIT 50
#define BAG_VALUE_LIMIT 1000

typedef struct {
    int bag_id;
    int weight;
    int value;
} Bag;

Bag bags[NUM_BAGS];

void *handler(void *arg) {
    int thread_id = *(int *) arg;
    int start_index = thread_id * NUM_BAGS / NUM_THREADS;
    int end_index = (thread_id + 1) * NUM_BAGS / NUM_THREADS - 1;

    for (int i = start_index; i <= end_index; i++) {
        if (bags[i].weight > BAG_WEIGHT_LIMIT || bags[i].value > BAG_VALUE_LIMIT) {
            printf("Thread %d rejected bag %d\n", thread_id, i);
        } else {
            printf("Thread %d accepted bag %d\n", thread_id, i);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].bag_id = i;
        bags[i].weight = rand() % BAG_SIZE + 1;
        bags[i].value = rand() % BAG_VALUE_LIMIT + 1;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, handler, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}