//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_TRIES 1000

int invasion_occurred = 0;
int num_invasions = 0;
int num_tries = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    srand(thread_id);

    for (int i = 0; i < MAX_TRIES; i++) {
        int roll = rand() % 100;
        if (roll == 1) {
            pthread_mutex_lock(&mutex);
            invasion_occurred = 1;
            num_invasions++;
            pthread_mutex_unlock(&mutex);
            break;
        }
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Number of invasions: %d\n", num_invasions);
    printf("Invasion occurred: %s\n", invasion_occurred? "Yes" : "No");

    return 0;
}