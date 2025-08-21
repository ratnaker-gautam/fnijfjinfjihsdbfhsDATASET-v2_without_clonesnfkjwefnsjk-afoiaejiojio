//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

void *thread_func(void *param);

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1;
        pthread_create(&threads[i], NULL, thread_func, (void *)&thread_ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *thread_func(void *param) {
    int thread_id = *((int *)param);
    char *planet_name = (char *)malloc(10 * sizeof(char));
    int planet_index;

    sprintf(planet_name, "Planet %d", thread_id);

    printf("Thread %d is exploring %s.\n", thread_id, planet_name);

    planet_index = rand() % 3;

    switch (planet_index) {
        case 0:
            printf("Thread %d has discovered a new species of alien on %s!\n", thread_id, planet_name);
            break;
        case 1:
            printf("Thread %d has found evidence of ancient civilizations on %s.\n", thread_id, planet_name);
            break;
        case 2:
            printf("Thread %d has encountered hostile alien forces on %s.\n", thread_id, planet_name);
            break;
        default:
            printf("Thread %d has had an uneventful exploration of %s.\n", thread_id, planet_name);
            break;
    }

    free(planet_name);
}