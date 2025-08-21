//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    int start_index;
    int end_index;
};

void *count_stars(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int start_index = data->start_index;
    int end_index = data->end_index;

    int star_count = 0;

    for (int i = start_index; i <= end_index; i++) {
        if (i % 2 == 0) {
            star_count++;
        }
    }

    printf("Thread %d counted %d stars in the range [%d, %d]\n", thread_id, star_count, start_index, end_index);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];
    int start_index = 0;
    int end_index = 1000000;
    int range = end_index - start_index;
    int chunk_size = range / NUM_THREADS;

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].start_index = start_index + i * chunk_size;
        thread_data[i].end_index = thread_data[i].start_index + chunk_size - 1;

        int ret = pthread_create(&threads[i], NULL, count_stars, &thread_data[i]);
        if (ret!= 0) {
            printf("Error creating thread %d\n", i + 1);
            exit(1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}