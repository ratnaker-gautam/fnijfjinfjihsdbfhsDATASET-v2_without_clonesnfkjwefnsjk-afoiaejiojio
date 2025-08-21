//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 4
#define MAX_COUNT 10

typedef struct {
    int thread_id;
    int count_to;
} thread_data_t;

void* count_up(void* threadarg) {
    thread_data_t* data = (thread_data_t*) threadarg;
    int thread_id = data->thread_id;
    int count_to = data->count_to;

    printf("Thread %d starting...\n", thread_id);
    for (int i = 1; i <= count_to; ++i) {
        printf("Thread %d: %d\n", thread_id, i);
        usleep(100000); // Sleep for 100 milliseconds
    }
    printf("Thread %d finished!\n", thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int rc;

    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].count_to = MAX_COUNT;

        printf("Creating thread %d\n", i + 1);
        rc = pthread_create(&threads[i], NULL, count_up, (void*) &thread_data[i]);
        if (rc) {
            fprintf(stderr, "Error: unable to create thread %d, %d\n", i + 1, rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            fprintf(stderr, "Error: unable to join thread %d, %d\n", i + 1, rc);
            exit(-1);
        }
    }
    
    printf("All threads completed successfully!\n");
    pthread_exit(NULL);
}