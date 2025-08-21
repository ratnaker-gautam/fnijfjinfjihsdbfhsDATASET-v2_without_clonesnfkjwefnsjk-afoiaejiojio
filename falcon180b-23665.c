//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_MOVIES 100
#define MAX_RATINGS 100

struct movie {
    char title[50];
    int rating;
    int num_ratings;
};

struct thread_data {
    int thread_id;
    int start_index;
    int end_index;
    struct movie movies[MAX_MOVIES];
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;

    for (i = data->start_index; i <= data->end_index; i++) {
        printf("Thread %d processing movie %s\n", data->thread_id, data->movies[i].title);
        data->movies[i].rating = rand() % 101;
        data->movies[i].num_ratings++;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];
    int i, j;

    // Initialize movies
    for (i = 0; i < MAX_MOVIES; i++) {
        sprintf(thread_data[0].movies[i].title, "Movie %d", i + 1);
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].start_index = i * (MAX_MOVIES / NUM_THREADS);
        thread_data[i].end_index = (i + 1) * (MAX_MOVIES / NUM_THREADS) - 1;
        if (i == NUM_THREADS - 1) {
            thread_data[i].end_index = MAX_MOVIES - 1;
        }

        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print movie ratings
    for (i = 0; i < MAX_MOVIES; i++) {
        printf("Movie %s has a rating of %d based on %d ratings.\n", thread_data[0].movies[i].title, thread_data[0].movies[i].rating, thread_data[0].movies[i].num_ratings);
    }

    return 0;
}