//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_STARS 1000

typedef struct {
    int id;
    int x;
    int y;
    int z;
} Star;

Star stars[NUM_STARS];

void initStars() {
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].id = i + 1;
        stars[i].x = rand() % 1000;
        stars[i].y = rand() % 1000;
        stars[i].z = rand() % 1000;
    }
}

void *threadFunc(void *arg) {
    int threadId = *(int *) arg;
    printf("Thread %d started.\n", threadId);

    for (int i = threadId; i < NUM_STARS; i += NUM_THREADS) {
        printf("Thread %d exploring star %d.\n", threadId, stars[i].id);
        usleep(100000); // Simulate some work
    }

    printf("Thread %d finished.\n", threadId);
    return NULL;
}

int main() {
    initStars();

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, threadFunc, (void *) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}