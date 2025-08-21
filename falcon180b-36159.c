//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_MOVIES 100

typedef struct {
    char title[50];
    int rating;
} movie_t;

movie_t movies[MAX_MOVIES];

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;

    printf("Thread %d started\n", thread_id);

    for (int i = thread_id; i < MAX_MOVIES; i += NUM_THREADS) {
        movies[i].rating = rand() % 101; // Generate a random rating between 0 and 100
    }

    printf("Thread %d finished\n", thread_id);

    return NULL;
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

    printf("All threads finished\n");

    for (int i = 0; i < MAX_MOVIES; i++) {
        printf("Movie %s has a rating of %d\n", movies[i].title, movies[i].rating);
    }

    return 0;
}