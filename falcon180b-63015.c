//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_INVASIONS 10000
#define PROBABILITY 0.001

// Struct for passing data to threads
typedef struct {
    int id;
    int num_invasions;
} thread_data;

// Function for each thread to execute
void *count_invasions(void *arg) {
    thread_data *data = (thread_data *) arg;
    int num_invasions = 0;

    for (int i = 0; i < data->num_invasions; i++) {
        if (rand() % 10000 < PROBABILITY) {
            num_invasions++;
        }
    }

    printf("Thread %d counted %d invasions\n", data->id, num_invasions);
    pthread_exit(0);
}

int main() {
    srand(time(NULL));

    // Create threads
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].num_invasions = MAX_INVASIONS / NUM_THREADS;

        pthread_create(&threads[i], NULL, count_invasions, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}