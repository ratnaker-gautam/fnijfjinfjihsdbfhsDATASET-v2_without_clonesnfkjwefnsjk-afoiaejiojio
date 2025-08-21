//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 10
#define MAX_ALIEN_INVASIONS 1000000

int alien_invasions = 0;
int num_aliens = 0;

struct thread_data {
    int thread_id;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data*) arg;
    int thread_id = data->thread_id;
    int i;

    for (i = 0; i < 100000; i++) {
        if (alien_invasions >= MAX_ALIEN_INVASIONS) {
            break;
        }
        alien_invasions++;
        num_aliens++;
    }

    printf("Thread %d completed %d alien invasions\n", thread_id, alien_invasions - MAX_ALIEN_INVASIONS);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));
    alien_invasions = rand() % MAX_ALIEN_INVASIONS;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total alien invasions: %d\n", alien_invasions);
    printf("Total number of aliens: %d\n", num_aliens);

    return 0;
}